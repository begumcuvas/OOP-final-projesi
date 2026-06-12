// ============================================================
// ExceptionDetector.cpp — İstisna Tabanlı Tespit
// ============================================================
#include "../include/ExceptionDetector.h"
#include <windows.h>

ExceptionDetector::ExceptionDetector()
    : IDetector(
        "Exception-Based Detection",
        "SEH / Exception",
        "OutputDebugString, CloseHandle ve SEH exception teknikleri"
    )
{}

DetectionResult ExceptionDetector::detect() {
    return checkOutputDebugString();
}

std::vector<DetectionResult> ExceptionDetector::detectAll() {
    return {
        checkOutputDebugString(),
        checkCloseHandleException(),
        checkSingleStepException()
    };
}

// ── Teknik: OutputDebugString ────────────────────────────────
// Debugger altında OutputDebugString GetLastError'u sıfırlamaz
DetectionResult ExceptionDetector::checkOutputDebugString() {
    bool detected = false;

    SetLastError(0xDEAD); // Sahte hata kodu
    OutputDebugStringA("ANTIDEBUG_PROBE");
    DWORD err = GetLastError();

    // Debugger altında err == 0, normalde err == 0xDEAD kalır
    detected = (err == 0);

    return DetectionResult(
        "OutputDebugString",
        "ExceptionDetector",
        detected,
        70.0,
        detected
            ? "OutputDebugString GetLastError'u sifirlamis (0) — Debugger mevcut!"
            : "GetLastError korunmus (0xDEAD) — Debugger yok.",
        detected
            ? "OutputDebugString teknigi debugger varligini dogruladi."
            : "SEH OutputDebugString teknigi temiz.",
        detected ? ThreatLevel::MEDIUM : ThreatLevel::NONE
    );
}

// ── Teknik: CloseHandle Geçersiz Handle İstisnası ────────────
// Debugger altında EXCEPTION_INVALID_HANDLE fırlatılır
DetectionResult ExceptionDetector::checkCloseHandleException() {
    bool detected = false;

    __try {
        // Geçersiz handle ile CloseHandle — debugger altında exception
        CloseHandle((HANDLE)0x1234);
    }
    __except (GetExceptionCode() == EXCEPTION_INVALID_HANDLE
              ? EXCEPTION_EXECUTE_HANDLER
              : EXCEPTION_CONTINUE_SEARCH) {
        // Exception yakalandıysa debugger var
        detected = true;
    }

    return DetectionResult(
        "CloseHandle Exception",
        "ExceptionDetector",
        detected,
        75.0,
        detected
            ? "EXCEPTION_INVALID_HANDLE yakalandi — Debugger exception handling aktif!"
            : "CloseHandle(invalid) sessizce basarisiz oldu — Normal.",
        detected
            ? "Debugger gecersiz handle exception'ini aktardi."
            : "Exception tabanli tespit temiz.",
        detected ? ThreatLevel::HIGH : ThreatLevel::NONE
    );
}

// ── Teknik: Single Step Exception (INT 3 / Trap Flag) ────────
DetectionResult ExceptionDetector::checkSingleStepException() {
    bool detected = false;

    __try {
        __asm {
            pushfd              // EFLAGS'i yığına it
            or dword ptr [esp], 0x100  // Trap Flag (TF) set et
            popfd               // EFLAGS'i geri yükle
            nop                 // Sonraki komutta SINGLE_STEP exception fırlatılır
        }
    }
    __except (GetExceptionCode() == EXCEPTION_SINGLE_STEP
              ? EXCEPTION_EXECUTE_HANDLER
              : EXCEPTION_CONTINUE_SEARCH) {
        // Debugger altında bu exception debugger'a gider, bize gelmez
        detected = false; // Exception bize geldi -> Debugger YOK
    }
    // Exception bize gelmedi -> Debugger aldı
    // Not: Bu tersine mantık — exception handler çalıştıysa temiz

    return DetectionResult(
        "Single Step (Trap Flag)",
        "ExceptionDetector",
        detected,
        65.0,
        detected
            ? "EXCEPTION_SINGLE_STEP debugger tarafindan islendi — Tespit edildi!"
            : "Trap Flag exception bize ulasti — Debugger yok.",
        detected
            ? "Trap flag exception debugger tarafindan ele gecirildi."
            : "Single step exception mekanizmasi normal calisti.",
        detected ? ThreatLevel::MEDIUM : ThreatLevel::NONE
    );
}
