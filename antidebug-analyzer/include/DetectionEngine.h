#pragma once
// ============================================================
// DetectionEngine.h — Ana Tespit Motoru
// Tüm dedektörleri yönetir, polimorfik çalıştırır
// ============================================================
#ifndef DETECTION_ENGINE_H
#define DETECTION_ENGINE_H

#include "IDetector.h"
#include "DetectionResult.h"
#include <vector>
#include <memory>
#include <functional>

// İlerleme callback typedef
using ProgressCallback = std::function<void(const std::string&, int, int)>;

class DetectionEngine {
public:
    DetectionEngine();
    ~DetectionEngine() = default;

    // Kopyalama yasaklı (unique_ptr sahipliği)
    DetectionEngine(const DetectionEngine&)            = delete;
    DetectionEngine& operator=(const DetectionEngine&) = delete;

    // Dedektör ekle (ownership alır)
    void addDetector(std::unique_ptr<IDetector> detector);

    // Tüm dedektörleri çalıştır (polimorfik dispatch)
    std::vector<DetectionResult> runAll();

    // Sadece belirli kategoriyi çalıştır
    std::vector<DetectionResult> runCategory(const std::string& category);

    // İlerleme callback ayarla
    void setProgressCallback(ProgressCallback cb) { m_progressCb = cb; }

    // İstatistikler
    int  getTotalDetectors()  const;
    int  getDetectedCount()   const;
    int  getCleanCount()      const;
    bool anyDetected()        const;

    // En yüksek tehdit seviyesi
    ThreatLevel getOverallThreatLevel() const;

    // Sonuçlara erişim
    const std::vector<DetectionResult>& getResults() const { return m_results; }

private:
    std::vector<std::unique_ptr<IDetector>> m_detectors; // Polimorfik liste
    std::vector<DetectionResult>            m_results;
    ProgressCallback                        m_progressCb;

    void recordResult(const DetectionResult& result);
};

#endif // DETECTION_ENGINE_H
