// ============================================================
// HeapDetector.cpp — Heap Bayrakları Tespiti
// ============================================================
#include "../include/HeapDetector.h"
#include <windows.h>

HeapDetector::HeapDetector()
    : IDetector(
        "Heap Flag Detection",
        "Memory Analysis",
        "Heap Flags ve ForceFlags degerleri debugger varligi isaret eder"
    )
{}

DetectionResult HeapDetector::detect() {
    return checkHeapFlags();
}

std::vector<DetectionResult> HeapDetector::detectAll() {
    return {
        checkHeapFlags(),
        checkHeapForceFlags(),
        checkNtGlobalFlag()
    };
}

// ── Teknik: Heap Flags ───────────────────────────────────────
// Normal: HEAP_GROWABLE (0x2)
// Debugger altinda: 0x50000062 (ek bayraklar set edilir)
DetectionResult HeapDetector::checkHeapFlags() {
    bool  detected     = false;
    DWORD heapFlags    = 0;
    DWORD expectedFlag = 0x2; // Sadece HEAP_GROWABLE

    __try {
#ifdef _WIN64
        PPEB pPEB = (PPEB)__readgsqword(0x60);
        if (pPEB) {
            PVOID heapBase = pPEB->ProcessHeap;
            if (heapBase) {
                // Heap + 0x70 = Flags (x64)
                heapFlags = *(DWORD*)((BYTE*)heapBase + 0x70);
                detected  = (heapFlags & ~expectedFlag) != 0;
            }
        }
#else
        DWORD pebAddr = 0;
        __asm { mov eax, fs:[0x30]; mov pebAddr, eax }
        PVOID heapBase = *(PVOID*)(pebAddr + 0x18);
        if (heapBase) {
            heapFlags = *(DWORD*)((BYTE*)heapBase + 0x40);
            detected  = (heapFlags & ~expectedFlag) != 0;
        }
#endif
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        detected = false;
    }

    char buf[32];
    sprintf_s(buf, "0x%08X", heapFlags);

    return DetectionResult(
        "Heap Flags",
        "HeapDetector",
        detected,
        80.0,
        std::string("Heap Flags = ") + buf +
            (detected ? " — Debugger bayraklari tespit edildi!" : " — Normal."),
        detected
            ? "Heap yapisi debugger tarafindan degistirilmis."
            : "Heap flags normal.",
        detected ? ThreatLevel::MEDIUM : ThreatLevel::NONE
    );
}

// ── Teknik: Heap ForceFlags ──────────────────────────────────
DetectionResult HeapDetector::checkHeapForceFlags() {
    bool  detected    = false;
    DWORD forceFlags  = 0;

    __try {
#ifdef _WIN64
        PPEB pPEB = (PPEB)__readgsqword(0x60);
        if (pPEB && pPEB->ProcessHeap) {
            // Heap + 0x74 = ForceFlags (x64)
            forceFlags = *(DWORD*)((BYTE*)pPEB->ProcessHeap + 0x74);
            detected   = (forceFlags != 0);
        }
#else
        DWORD pebAddr = 0;
        __asm { mov eax, fs:[0x30]; mov pebAddr, eax }
        PVOID heapBase = *(PVOID*)(pebAddr + 0x18);
        if (heapBase) {
            forceFlags = *(DWORD*)((BYTE*)heapBase + 0x44);
            detected   = (forceFlags != 0);
        }
#endif
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        detected = false;
    }

    char buf[32];
    sprintf_s(buf, "0x%08X", forceFlags);

    return DetectionResult(
        "Heap ForceFlags",
        "HeapDetector",
        detected,
        80.0,
        std::string("Heap ForceFlags = ") + buf +
            (detected ? " — Sifirdan farkli: Debugger izleniyor!" : " — Sifir: Normal."),
        detected
            ? "ForceFlags != 0 debugger ayiklamali yigit kullanimini gosteriyor."
            : "ForceFlags temiz.",
        detected ? ThreatLevel::MEDIUM : ThreatLevel::NONE
    );
}

// ── Teknik: NtGlobalFlag (HeapDetector versiyonu) ────────────
DetectionResult HeapDetector::checkNtGlobalFlag() {
    bool  detected    = false;
    DWORD ntGlobalFlag = 0;
    static constexpr DWORD HEAP_DEBUG_FLAGS = 0x70;

    __try {
#ifdef _WIN64
        PPEB pPEB = (PPEB)__readgsqword(0x60);
        if (pPEB) ntGlobalFlag = pPEB->NtGlobalFlag;
#else
        DWORD pebAddr = 0;
        __asm { mov eax, fs:[0x30]; mov pebAddr, eax }
        ntGlobalFlag = *(DWORD*)(pebAddr + 0x68);
#endif
        detected = ((ntGlobalFlag & HEAP_DEBUG_FLAGS) != 0);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}

    char buf[32];
    sprintf_s(buf, "0x%08X", ntGlobalFlag);

    return DetectionResult(
        "NtGlobalFlag (Heap)",
        "HeapDetector",
        detected,
        85.0,
        std::string("NtGlobalFlag = ") + buf +
            (detected ? " — Heap debug bayraklari aktif!" : " — Normal."),
        detected
            ? "0x70 maskeleme yigin hata ayiklama izlerini gosteriyor."
            : "NtGlobalFlag temiz.",
        detected ? ThreatLevel::HIGH : ThreatLevel::NONE
    );
}
