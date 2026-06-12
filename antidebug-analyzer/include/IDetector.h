#pragma once
// ============================================================
// IDetector.h — Soyut Taban Sınıfı (Abstract Base Class)
// Anti-Debugging Analysis Tool — OOP Security Framework
// ============================================================
#ifndef IDETECTOR_H
#define IDETECTOR_H

#include "DetectionResult.h"
#include <string>
#include <vector>

// ============================================================
// IDetector — Tüm dedektörlerin türetildiği soyut sınıf
// - detect()       : Saf sanal — alt sınıflar implement eder
// - getName()      : Teknik adını döndürür
// - getCategory()  : Kategori adını döndürür
// - isEnabled()    : Dedektör aktif mi?
// ============================================================
class IDetector {
protected:
    std::string m_name;        // Teknik adı
    std::string m_category;    // Kategori
    bool        m_enabled;     // Aktif mi?
    std::string m_description; // Kısa açıklama

public:
    // Constructor
    explicit IDetector(
        const std::string& name,
        const std::string& category,
        const std::string& description,
        bool enabled = true
    ) : m_name(name)
      , m_category(category)
      , m_description(description)
      , m_enabled(enabled)
    {}

    // Virtual destructor (polimorfizm için zorunlu)
    virtual ~IDetector() = default;

    // ── Saf Sanal Metod (alt sınıflar implement ETMEK ZORUNDA) ──
    virtual DetectionResult detect() = 0;

    // ── Sanal Metodlar (override edilebilir) ──
    virtual std::vector<DetectionResult> detectAll() {
        return { detect() };
    }

    // ── Accessor Metodlar ──
    const std::string& getName()        const { return m_name; }
    const std::string& getCategory()    const { return m_category; }
    const std::string& getDescription() const { return m_description; }
    bool               isEnabled()      const { return m_enabled; }
    void               setEnabled(bool v)     { m_enabled = v; }

    // ── Operatör ──
    bool operator==(const IDetector& other) const {
        return m_name == other.m_name;
    }
};

#endif // IDETECTOR_H
