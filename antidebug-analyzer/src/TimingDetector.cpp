// ============================================================
// TimingDetector.cpp — Zamanlama Tabanlı Tespit
// ============================================================
#include "../include/TimingDetector.h"
#include <windows.h>
#include <intrin.h>

TimingDetector::TimingDetector()
    : IDetector(
        "Timing-Based Detection",
        "Timing Attack",
        "RDTSC ve GetTickCount delta araciligiyla debugger yavaslatmasi tespiti"
    )
{}

DetectionResult TimingDetector::detect() {
    return checkRDTSCTiming();
}

std::vector<DetectionResult> TimingDetector::detectAll() {
    return {
        checkRDTSCTiming(),
        checkGetTickCountDelta(),
        checkQueryPerformanceCounter()
    };
}

// ── RDTSC okuma ──────────────────────────────────────────────
UINT64 TimingDetector::readRDTSC() {
    return __rdtsc(); // intrin.h - x86/x64
}

// ── Teknik 6: RDTSC Timing Attack ────────────────────────────
DetectionResult TimingDetector::checkRDTSCTiming() {
    UINT64 t1 = readRDTSC();
    // Küçük işlem (debugger altında burada durur)
    volatile DWORD dummy = 0;
    for (int i = 0; i < 100; ++i) dummy += i;
    UINT64 t2 = readRDTSC();

    UINT64 delta   = t2 - t1;
    bool   detected = (delta > RDTSC_THRESHOLD);

    char buf[64];
    sprintf_s(buf, "%llu cycles (esik: %llu)", delta, RDTSC_THRESHOLD);

    return DetectionResult(
        "RDTSC Timing Attack",
        "TimingDetector",
        detected,
        75.0,
        std::string("RDTSC delta = ") + buf +
            (detected ? " — Anormal gecikme: Debugger olabilir!" : " — Normal hiz."),
        detected
            ? "Debugger tek adim gecikmeleri neden oluyor. Timing saldirisi basarili."
            : "CPU zamanlama normal.",
        detected ? ThreatLevel::MEDIUM : ThreatLevel::NONE
    );
}

// ── Teknik 7: GetTickCount Delta ─────────────────────────────
DetectionResult TimingDetector::checkGetTickCountDelta() {
    DWORD t1 = GetTickCount();
    // Kasıtlı bir işlem
    volatile double x = 0.0;
    for (int i = 0; i < 1000; ++i) x += (double)i * 0.001;
    DWORD t2 = GetTickCount();

    DWORD delta    = t2 - t1;
    bool  detected = (delta > TICKCOUNT_THRESHOLD_MS);

    char buf[64];
    sprintf_s(buf, "%u ms (esik: %u ms)", delta, TICKCOUNT_THRESHOLD_MS);

    return DetectionResult(
        "GetTickCount Delta",
        "TimingDetector",
        detected,
        70.0,
        std::string("TickCount delta = ") + buf +
            (detected ? " — Anormal gecikme tespit edildi!" : " — Normal."),
        detected
            ? "Yuksek GetTickCount farki debugger single-step gecikmesini isaret ediyor."
            : "Zamanlama normal aralikta.",
        detected ? ThreatLevel::MEDIUM : ThreatLevel::NONE
    );
}

// ── Teknik 8: QueryPerformanceCounter ────────────────────────
DetectionResult TimingDetector::checkQueryPerformanceCounter() {
    LARGE_INTEGER freq, t1, t2;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t1);

    volatile DWORD d = 0;
    for (int i = 0; i < 500; ++i) d ^= (DWORD)i;

    QueryPerformanceCounter(&t2);

    // Mikrosaniyeye çevir
    double elapsedUs = (double)(t2.QuadPart - t1.QuadPart) * 1e6 / freq.QuadPart;
    bool   detected  = (elapsedUs > 5000.0); // 5ms threshold

    char buf[64];
    sprintf_s(buf, "%.2f us (esik: 5000 us)", elapsedUs);

    return DetectionResult(
        "QueryPerformanceCounter",
        "TimingDetector",
        detected,
        72.0,
        std::string("QPC elapsed = ") + buf +
            (detected ? " — Yuksek latency: Debugger izleniyor!" : " — Normal latency."),
        detected
            ? "Performans sayacı anormal gecikme gosteriyor."
            : "Performans sayaci normal.",
        detected ? ThreatLevel::LOW : ThreatLevel::NONE
    );
}
