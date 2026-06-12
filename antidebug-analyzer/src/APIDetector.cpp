// ============================================================
// APIDetector.cpp — Windows API Tabanlı Tespit
// ============================================================
#include "../include/APIDetector.h"
#include <windows.h>

APIDetector::APIDetector()
    : IDetector(
        "API-Based Detection",
        "Windows API",
        "IsDebuggerPresent ve CheckRemoteDebuggerPresent API kontrolleri"
    )
{}

DetectionResult APIDetector::detect() {
    // Ana tespit: IsDebuggerPresent
    return checkIsDebuggerPresent();
}

std::vector<DetectionResult> APIDetector::detectAll() {
    return {
        checkIsDebuggerPresent(),
        checkRemoteDebugger()
    };
}

// ── Teknik 1: IsDebuggerPresent ──────────────────────────────
DetectionResult APIDetector::checkIsDebuggerPresent() {
    bool detected = (IsDebuggerPresent() != FALSE);

    return DetectionResult(
        "IsDebuggerPresent",
        "APIDetector",
        detected,
        100.0,
        detected
            ? "Kernel32!IsDebuggerPresent() TRUE dondu — debugger aktif!"
            : "IsDebuggerPresent() FALSE — debugger bulunamadi.",
        detected
            ? "Surecin debugger altinda calistigi kesinlesmistir."
            : "Normal calisma ortami.",
        detected ? ThreatLevel::CRITICAL : ThreatLevel::NONE
    );
}

// ── Teknik 2: CheckRemoteDebuggerPresent ─────────────────────
DetectionResult APIDetector::checkRemoteDebugger() {
    BOOL remoteDebug = FALSE;
    BOOL success = CheckRemoteDebuggerPresent(GetCurrentProcess(), &remoteDebug);

    bool detected = (success && remoteDebug);

    return DetectionResult(
        "CheckRemoteDebuggerPresent",
        "APIDetector",
        detected,
        95.0,
        detected
            ? "Uzak debugger (remote debugger) tespit edildi!"
            : "Uzak debugger baglantisi bulunamadi.",
        detected
            ? "Remote debugging aktif — WinDbg veya benzeri debugger kullaniliyor olabilir."
            : "Uzak hata ayiklama yok.",
        detected ? ThreatLevel::CRITICAL : ThreatLevel::NONE
    );
}
