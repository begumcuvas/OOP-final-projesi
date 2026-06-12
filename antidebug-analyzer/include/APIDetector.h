#pragma once
// ============================================================
// APIDetector.h — Windows API Tabanlı Dedektör
// Teknikler: IsDebuggerPresent, CheckRemoteDebuggerPresent
// ============================================================
#ifndef API_DETECTOR_H
#define API_DETECTOR_H

#include "IDetector.h"

class APIDetector : public IDetector {
public:
    APIDetector();
    ~APIDetector() override = default;

    // IDetector::detect() implementasyonu
    DetectionResult detect() override;

    // Tüm API tekniklerini çalıştır
    std::vector<DetectionResult> detectAll() override;

private:
    DetectionResult checkIsDebuggerPresent();
    DetectionResult checkRemoteDebugger();
};

#endif // API_DETECTOR_H
