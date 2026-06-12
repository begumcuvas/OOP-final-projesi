#pragma once
// ============================================================
// ExceptionDetector.h — İstisna Tabanlı Dedektör
// Teknikler: OutputDebugString SEH, CloseHandle istisna
// ============================================================
#ifndef EXCEPTION_DETECTOR_H
#define EXCEPTION_DETECTOR_H

#include "IDetector.h"

class ExceptionDetector : public IDetector {
public:
    ExceptionDetector();
    ~ExceptionDetector() override = default;

    DetectionResult              detect()    override;
    std::vector<DetectionResult> detectAll() override;

private:
    DetectionResult checkOutputDebugString();
    DetectionResult checkCloseHandleException();
    DetectionResult checkSingleStepException();
};

#endif // EXCEPTION_DETECTOR_H
