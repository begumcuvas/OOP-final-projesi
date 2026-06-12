#pragma once
// ============================================================
// TimingDetector.h — Zamanlama Tabanlı Dedektör
// Teknikler: RDTSC timing, GetTickCount delta
// ============================================================
#ifndef TIMING_DETECTOR_H
#define TIMING_DETECTOR_H

#include "IDetector.h"

class TimingDetector : public IDetector {
public:
    // Eşik değerleri (mikrosaniye / milisaniye)
    static constexpr UINT64 RDTSC_THRESHOLD      = 1000000ULL; // 1M cycle
    static constexpr DWORD  TICKCOUNT_THRESHOLD_MS = 100;       // 100ms

    TimingDetector();
    ~TimingDetector() override = default;

    DetectionResult              detect()    override;
    std::vector<DetectionResult> detectAll() override;

private:
    DetectionResult checkRDTSCTiming();
    DetectionResult checkGetTickCountDelta();
    DetectionResult checkQueryPerformanceCounter();

    // RDTSC oku (x86/x64)
    static UINT64 readRDTSC();
};

#endif // TIMING_DETECTOR_H
