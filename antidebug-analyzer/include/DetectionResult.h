#pragma once
// ============================================================
// DetectionResult.h — Tespit Sonucu Veri Yapısı
// Anti-Debugging Analysis Tool — OOP Security Framework
// ============================================================
#ifndef DETECTION_RESULT_H
#define DETECTION_RESULT_H

#include <string>
#include <chrono>

// Tehdit seviyesi enum
enum class ThreatLevel {
    NONE     = 0,
    LOW      = 1,
    MEDIUM   = 2,
    HIGH     = 3,
    CRITICAL = 4
};

// Tespit sonucu veri sınıfı
class DetectionResult {
public:
    std::string  techniqueName;       // Teknik adı
    std::string  detectorClass;       // Hangi sınıf tespit etti
    bool         isDetected;          // Debugger tespit edildi mi?
    double       confidencePercent;   // Güven oranı (0-100)
    std::string  description;         // Açıklama
    std::string  recommendation;      // Öneri
    ThreatLevel  threatLevel;         // Tehdit seviyesi
    long long    executionTimeUs;     // Çalışma süresi (mikrosaniye)

    // Varsayılan constructor
    DetectionResult()
        : isDetected(false)
        , confidencePercent(0.0)
        , threatLevel(ThreatLevel::NONE)
        , executionTimeUs(0)
    {}

    // Tam constructor
    DetectionResult(
        const std::string& name,
        const std::string& cls,
        bool detected,
        double confidence,
        const std::string& desc,
        const std::string& rec,
        ThreatLevel level
    ) : techniqueName(name)
      , detectorClass(cls)
      , isDetected(detected)
      , confidencePercent(confidence)
      , description(desc)
      , recommendation(rec)
      , threatLevel(level)
      , executionTimeUs(0)
    {}

    // Tehdit seviyesi string döndür
    std::string threatLevelStr() const {
        switch (threatLevel) {
            case ThreatLevel::NONE:     return "NONE";
            case ThreatLevel::LOW:      return "LOW";
            case ThreatLevel::MEDIUM:   return "MEDIUM";
            case ThreatLevel::HIGH:     return "HIGH";
            case ThreatLevel::CRITICAL: return "CRITICAL";
            default:                    return "UNKNOWN";
        }
    }

    // Sonuç string döndür
    std::string statusStr() const {
        return isDetected ? "DETECTED" : "CLEAN";
    }
};

#endif // DETECTION_RESULT_H
