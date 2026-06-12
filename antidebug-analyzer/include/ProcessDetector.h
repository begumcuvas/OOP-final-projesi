#pragma once
// ============================================================
// ProcessDetector.h — Süreç Tabanlı Dedektör
// Teknikler: Parent process kontrolü, bilinen debugger süreçleri
// ============================================================
#ifndef PROCESS_DETECTOR_H
#define PROCESS_DETECTOR_H

#include "IDetector.h"
#include <string>
#include <vector>

class ProcessDetector : public IDetector {
public:
    ProcessDetector();
    ~ProcessDetector() override = default;

    DetectionResult              detect()    override;
    std::vector<DetectionResult> detectAll() override;

private:
    DetectionResult checkParentProcess();
    DetectionResult checkKnownDebuggers();
    DetectionResult checkDebuggerWindow();

    // Bilinen debugger süreç adları
    static const std::vector<std::string> KNOWN_DEBUGGERS;

    // Yardımcı: PID'den süreç adı al
    std::string getProcessName(DWORD pid);
    // Yardımcı: Mevcut sürecin parent PID'ini al
    DWORD getParentProcessId();
};

#endif // PROCESS_DETECTOR_H
