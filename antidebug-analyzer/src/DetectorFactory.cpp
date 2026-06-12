// ============================================================
// DetectorFactory.cpp — Factory Pattern Implementasyonu
// ============================================================
#include "../include/DetectorFactory.h"
#include "../include/APIDetector.h"
#include "../include/PEBDetector.h"
#include "../include/HeapDetector.h"
#include "../include/TimingDetector.h"
#include "../include/HardwareDetector.h"
#include "../include/ProcessDetector.h"
#include "../include/ExceptionDetector.h"
#include <stdexcept>
#include <algorithm>

// ── Tek Dedektör Oluştur ─────────────────────────────────────
std::unique_ptr<IDetector> DetectorFactory::create(DetectorType type) {
    switch (type) {
        case DetectorType::API_DETECTOR:       return std::make_unique<APIDetector>();
        case DetectorType::PEB_DETECTOR:       return std::make_unique<PEBDetector>();
        case DetectorType::HEAP_DETECTOR:      return std::make_unique<HeapDetector>();
        case DetectorType::TIMING_DETECTOR:    return std::make_unique<TimingDetector>();
        case DetectorType::HARDWARE_DETECTOR:  return std::make_unique<HardwareDetector>();
        case DetectorType::PROCESS_DETECTOR:   return std::make_unique<ProcessDetector>();
        case DetectorType::EXCEPTION_DETECTOR: return std::make_unique<ExceptionDetector>();
        default:
            throw std::invalid_argument("Bilinmeyen DetectorType!");
    }
}

// ── Tüm Dedektörleri Oluştur ─────────────────────────────────
std::vector<std::unique_ptr<IDetector>> DetectorFactory::createAll() {
    std::vector<std::unique_ptr<IDetector>> detectors;
    detectors.push_back(std::make_unique<APIDetector>());
    detectors.push_back(std::make_unique<PEBDetector>());
    detectors.push_back(std::make_unique<HeapDetector>());
    detectors.push_back(std::make_unique<TimingDetector>());
    detectors.push_back(std::make_unique<HardwareDetector>());
    detectors.push_back(std::make_unique<ProcessDetector>());
    detectors.push_back(std::make_unique<ExceptionDetector>());
    return detectors;
}

// ── İsme Göre Oluştur ────────────────────────────────────────
std::unique_ptr<IDetector> DetectorFactory::createByName(const std::string& name) {
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    if (lower == "api")       return create(DetectorType::API_DETECTOR);
    if (lower == "peb")       return create(DetectorType::PEB_DETECTOR);
    if (lower == "heap")      return create(DetectorType::HEAP_DETECTOR);
    if (lower == "timing")    return create(DetectorType::TIMING_DETECTOR);
    if (lower == "hardware")  return create(DetectorType::HARDWARE_DETECTOR);
    if (lower == "process")   return create(DetectorType::PROCESS_DETECTOR);
    if (lower == "exception") return create(DetectorType::EXCEPTION_DETECTOR);

    throw std::invalid_argument("Bilinmeyen dedektör adı: " + name);
}

// ── Mevcut Dedektörleri Listele ──────────────────────────────
std::vector<std::string> DetectorFactory::getAvailableDetectors() {
    return {
        "api", "peb", "heap", "timing", "hardware", "process", "exception"
    };
}
