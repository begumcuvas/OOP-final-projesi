// ============================================================
// DetectionEngine.cpp — Ana Tespit Motoru
// ============================================================
#include "../include/DetectionEngine.h"
#include "../include/Logger.h"
#include <chrono>
#include <algorithm>

DetectionEngine::DetectionEngine() {}

void DetectionEngine::addDetector(std::unique_ptr<IDetector> detector) {
    if (detector)
        m_detectors.push_back(std::move(detector));
}

// ── Tüm Dedektörleri Çalıştır (Polimorfik Dispatch) ─────────
std::vector<DetectionResult> DetectionEngine::runAll() {
    m_results.clear();
    int total   = 0;
    int current = 0;

    // Toplam teknik sayısını hesapla
    for (const auto& det : m_detectors)
        if (det->isEnabled()) total++;

    LOG_INFO("Analiz basliyor — " + std::to_string(total) + " detektor.");

    for (const auto& det : m_detectors) {
        if (!det->isEnabled()) continue;

        // Progress callback
        if (m_progressCb)
            m_progressCb(det->getName(), current, total);

        // detectAll() çağrısı — sanal metod dispatch (polimorfizm)
        auto startTime = std::chrono::high_resolution_clock::now();
        auto results   = det->detectAll();    // <<< Polimorfik çağrı
        auto endTime   = std::chrono::high_resolution_clock::now();

        auto durationUs = std::chrono::duration_cast<std::chrono::microseconds>(
            endTime - startTime).count();

        for (auto& r : results) {
            r.executionTimeUs = durationUs / (long long)results.size();
            recordResult(r);
        }

        ++current;
        if (m_progressCb)
            m_progressCb(det->getName(), current, total);
    }

    LOG_INFO("Analiz tamamlandi — " + std::to_string(m_results.size()) + " sonuc.");
    return m_results;
}

// ── Kategori Bazlı Çalıştır ──────────────────────────────────
std::vector<DetectionResult> DetectionEngine::runCategory(const std::string& category) {
    std::vector<DetectionResult> catResults;
    for (const auto& det : m_detectors) {
        if (!det->isEnabled() || det->getCategory() != category) continue;
        auto res = det->detectAll();
        for (auto& r : res) catResults.push_back(r);
    }
    return catResults;
}

void DetectionEngine::recordResult(const DetectionResult& result) {
    m_results.push_back(result);
    if (result.isDetected)
        LOG_WARN("DETECTED: " + result.techniqueName + " — " + result.description);
}

// ── İstatistikler ─────────────────────────────────────────────
int DetectionEngine::getTotalDetectors() const {
    return (int)m_detectors.size();
}

int DetectionEngine::getDetectedCount() const {
    int cnt = 0;
    for (const auto& r : m_results) if (r.isDetected) ++cnt;
    return cnt;
}

int DetectionEngine::getCleanCount() const {
    int cnt = 0;
    for (const auto& r : m_results) if (!r.isDetected) ++cnt;
    return cnt;
}

bool DetectionEngine::anyDetected() const {
    for (const auto& r : m_results) if (r.isDetected) return true;
    return false;
}

ThreatLevel DetectionEngine::getOverallThreatLevel() const {
    ThreatLevel max = ThreatLevel::NONE;
    for (const auto& r : m_results)
        if (r.threatLevel > max) max = r.threatLevel;
    return max;
}
