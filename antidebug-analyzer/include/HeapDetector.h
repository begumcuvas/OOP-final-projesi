#pragma once
// ============================================================
// HeapDetector.h — Heap Bayrakları Dedektörü
// Teknikler: NtGlobalFlag, Heap ForceFlags
// ============================================================
#ifndef HEAP_DETECTOR_H
#define HEAP_DETECTOR_H

#include "IDetector.h"

class HeapDetector : public IDetector {
public:
    HeapDetector();
    ~HeapDetector() override = default;

    DetectionResult              detect()    override;
    std::vector<DetectionResult> detectAll() override;

private:
    DetectionResult checkHeapFlags();
    DetectionResult checkHeapForceFlags();
    DetectionResult checkNtGlobalFlag();
};

#endif // HEAP_DETECTOR_H
