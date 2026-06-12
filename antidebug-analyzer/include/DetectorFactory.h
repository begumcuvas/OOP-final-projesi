#pragma once
// ============================================================
// DetectorFactory.h — Factory Pattern Dedektör Üretici
// Dedektör nesnelerini merkezi olarak oluşturur
// ============================================================
#ifndef DETECTOR_FACTORY_H
#define DETECTOR_FACTORY_H

#include "IDetector.h"
#include <memory>
#include <string>
#include <vector>

// Dedektör türleri enum
enum class DetectorType {
    API_DETECTOR,
    PEB_DETECTOR,
    HEAP_DETECTOR,
    TIMING_DETECTOR,
    HARDWARE_DETECTOR,
    PROCESS_DETECTOR,
    EXCEPTION_DETECTOR,
    ALL
};

class DetectorFactory {
public:
    // Tek bir dedektör oluştur
    static std::unique_ptr<IDetector> create(DetectorType type);

    // Tüm dedektörleri oluştur
    static std::vector<std::unique_ptr<IDetector>> createAll();

    // İsme göre oluştur
    static std::unique_ptr<IDetector> createByName(const std::string& name);

    // Kayıtlı dedektör isimlerini listele
    static std::vector<std::string> getAvailableDetectors();

private:
    // Factory sadece static metodlar içerir — instance oluşturulamaz
    DetectorFactory()  = delete;
    ~DetectorFactory() = delete;
};

#endif // DETECTOR_FACTORY_H
