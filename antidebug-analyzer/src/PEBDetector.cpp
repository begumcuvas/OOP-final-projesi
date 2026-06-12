// ============================================================
// PEBDetector.cpp — Process Environment Block Tespiti
// ============================================================
#include "../include/PEBDetector.h"
#include <iostream>

PEBDetector::PEBDetector()
    : IDetector(
        "PEB Detection",
        "Memory Analysis",
        "PEB BeingDebugged, NtQueryInformationProcess, NtGlobalFlag kontrolleri"
    )
{}

DetectionResult PEBDetector::detect() {
    return checkPEBBeingDebugged();
}

std::vector<DetectionResult> PEBDetector::detectAll() {
    return {
        checkPEBBeingDebugged(),
        checkNtQueryInformationProcess(),
        checkPEBNtGlobalFlag()
    };
}

// ── Teknik 3: PEB->BeingDebugged ────────────────────────────
DetectionResult PEBDetector::checkPEBBeingDebugged() {
    bool detected = false;

#ifdef _WIN64
    // x64: gs:[0x60] = PEB adresi, PEB+2 = BeingDebugged
    BYTE beingDebugged = 0;
    __try {
        PPEB pPEB = (PPEB)__readgsqword(0x60);
        beingDebugged = pPEB->BeingDebugged;
        detected = (beingDebugged != 0);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        detected = false;
    }
#else
    // x86: fs:[0x30] = PEB adresi
    __asm {
        mov eax, fs:[0x30]    ; PEB
        mov al, [eax + 0x02]  ; BeingDebugged
        mov beingDebugged, al
    }
    detected = (beingDebugged != 0);
#endif

    return DetectionResult(
        "PEB BeingDebugged",
        "PEBDetector",
        detected,
        95.0,
        detected
            ? "PEB->BeingDebugged = 1 — Debugger alti calistirma tespit edildi!"
            : "PEB->BeingDebugged = 0 — Normal calisma.",
        detected
            ? "Surecin PEB yapisi debugger'in varligini dogruluyor."
            : "PEB temiz.",
        detected ? ThreatLevel::CRITICAL : ThreatLevel::NONE
    );
}

// ── Teknik 4: NtQueryInformationProcess (Debug Port) ─────────
DetectionResult PEBDetector::checkNtQueryInformationProcess() {
    bool detected  = false;
    bool apiExists = false;

    HMODULE hNtDll = GetModuleHandleA("ntdll.dll");
    if (hNtDll) {
        NtQueryInfoProcess pNtQIP = (NtQueryInfoProcess)
            GetProcAddress(hNtDll, "NtQueryInformationProcess");

        if (pNtQIP) {
            apiExists = true;
            DWORD debugPort = 0;
            NTSTATUS status = pNtQIP(
                GetCurrentProcess(),
                7,  // ProcessDebugPort
                &debugPort,
                sizeof(DWORD),
                nullptr
            );
            if (NT_SUCCESS(status)) {
                detected = (debugPort != 0);
            }
        }
    }

    return DetectionResult(
        "NtQueryInformationProcess",
        "PEBDetector",
        detected,
        90.0,
        detected
            ? "ProcessDebugPort != 0 — Aktif debug session tespit edildi!"
            : (apiExists
                ? "ProcessDebugPort = 0 — Debug session yok."
                : "NtQueryInformationProcess API bulunamadi (ntdll.dll)."),
        detected
            ? "Kernel seviyesinde debugger port aktif."
            : "Kernel debug port temiz.",
        detected ? ThreatLevel::HIGH : ThreatLevel::NONE
    );
}

// ── Teknik 5: PEB NtGlobalFlag ───────────────────────────────
DetectionResult PEBDetector::checkPEBNtGlobalFlag() {
    bool    detected  = false;
    DWORD   ntGlobalFlag = 0;
    // Normal: 0, Debugger altinda: 0x70 (FLG_HEAP_ENABLE_TAIL_CHECK |
    //         FLG_HEAP_ENABLE_FREE_CHECK | FLG_HEAP_VALIDATE_PARAMETERS)
    static constexpr DWORD DEBUG_FLAGS = 0x70;

    __try {
#ifdef _WIN64
        PPEB pPEB = (PPEB)__readgsqword(0x60);
        ntGlobalFlag = pPEB->NtGlobalFlag;
#else
        __asm {
            mov eax, fs:[0x30]
            mov eax, [eax + 0x68]
            mov ntGlobalFlag, eax
        }
#endif
        detected = ((ntGlobalFlag & DEBUG_FLAGS) == DEBUG_FLAGS);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        detected = false;
    }

    char hexBuf[20];
    sprintf_s(hexBuf, "0x%08X", ntGlobalFlag);

    return DetectionResult(
        "PEB NtGlobalFlag",
        "PEBDetector",
        detected,
        85.0,
        std::string("NtGlobalFlag = ") + hexBuf +
            (detected ? " — Debug bayraklari (0x70) tespit edildi!" : " — Normal."),
        detected
            ? "Heap debug bayraklari debugger varligini isaret ediyor."
            : "NtGlobalFlag normal deger.",
        detected ? ThreatLevel::HIGH : ThreatLevel::NONE
    );
}
