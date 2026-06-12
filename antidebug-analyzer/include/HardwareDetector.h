#pragma once
// ============================================================
// HardwareDetector.h — Donanım Kesme Noktası Dedektörü
// Teknikler: Debug Register DR0-DR3 kontrolü (via CONTEXT)
// ============================================================
#ifndef HARDWARE_DETECTOR_H
#define HARDWARE_DETECTOR_H

#include "IDetector.h"
#include <windows.h>

class HardwareDetector : public IDetector {
public:
    HardwareDetector();
    ~HardwareDetector() override = default;

    DetectionResult              detect()    override;
    std::vector<DetectionResult> detectAll() override;

private:
    // Thread context üzerinden DR0-DR3 oku
    DetectionResult checkDebugRegisters();
    // GetThreadContext ile CONTEXT yapısını al
    bool getThreadContext(CONTEXT& ctx);
};

#endif // HARDWARE_DETECTOR_H
