// ============================================================
// HardwareDetector.cpp — Donanım Kesme Noktası Tespiti
// ============================================================
#include "../include/HardwareDetector.h"

HardwareDetector::HardwareDetector()
    : IDetector(
        "Hardware Breakpoint Detection",
        "CPU Debug Registers",
        "DR0-DR3 debug registerlarini okuyarak donanim BP tespiti"
    )
{}

DetectionResult HardwareDetector::detect() {
    return checkDebugRegisters();
}

std::vector<DetectionResult> HardwareDetector::detectAll() {
    return { checkDebugRegisters() };
}

bool HardwareDetector::getThreadContext(CONTEXT& ctx) {
    ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    return (GetThreadContext(GetCurrentThread(), &ctx) != FALSE);
}

// ── Teknik: Debug Register DR0-DR3 ───────────────────────────
// Debugger donanım breakpoint koyduğunda DR0-DR3'ü doldurur
DetectionResult HardwareDetector::checkDebugRegisters() {
    bool    detected     = false;
    bool    contextOk    = false;
    ULONG_PTR dr[4]      = { 0, 0, 0, 0 };
    CONTEXT ctx          = {};

    __try {
        ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
        if (GetThreadContext(GetCurrentThread(), &ctx)) {
            contextOk = true;
            dr[0] = ctx.Dr0;
            dr[1] = ctx.Dr1;
            dr[2] = ctx.Dr2;
            dr[3] = ctx.Dr3;
            detected = (dr[0] || dr[1] || dr[2] || dr[3]);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        contextOk = false;
    }

    std::string desc;
    if (!contextOk) {
        desc = "CONTEXT alinamadi — GetThreadContext basarisiz.";
    } else if (detected) {
        char buf[256];
        sprintf_s(buf,
            "DR0=0x%llX DR1=0x%llX DR2=0x%llX DR3=0x%llX — Donanim BP tespit edildi!",
            (UINT64)dr[0], (UINT64)dr[1], (UINT64)dr[2], (UINT64)dr[3]);
        desc = buf;
    } else {
        desc = "DR0=DR1=DR2=DR3=0 — Donanim kesme noktasi yok.";
    }

    return DetectionResult(
        "Hardware Breakpoints (DR0-DR3)",
        "HardwareDetector",
        detected,
        95.0,
        desc,
        detected
            ? "Debugger donanim breakpoint noktasi ayarlamis. Kod analiz ediliyor!"
            : "Debug registerlar temiz.",
        detected ? ThreatLevel::CRITICAL : ThreatLevel::NONE
    );
}
