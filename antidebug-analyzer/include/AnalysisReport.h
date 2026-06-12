#pragma once
// ============================================================
// AnalysisReport.h — Analiz Raporu Üretici
// Sonuçları formatlar, dosyaya yazar
// ============================================================
#ifndef ANALYSIS_REPORT_H
#define ANALYSIS_REPORT_H

#include "DetectionResult.h"
#include <vector>
#include <string>

class AnalysisReport {
public:
    explicit AnalysisReport(const std::vector<DetectionResult>& results);
    ~AnalysisReport() = default;

    // Konsola detaylı rapor yazdır
    void printToConsole() const;

    // Dosyaya kaydet
    bool saveToFile(const std::string& filepath) const;

    // Özet string döndür
    std::string generateSummary() const;

    // Genel tehdit seviyesi
    ThreatLevel getOverallThreatLevel() const;
    std::string getOverallThreatStr()   const;

    // İstatistikler
    int getTotalChecks()    const;
    int getDetectedCount()  const;
    int getCleanCount()     const;
    double getRiskScore()   const; // 0.0 - 10.0

private:
    const std::vector<DetectionResult>& m_results;

    std::string buildHeader()    const;
    std::string buildTable()     const;
    std::string buildFooter()    const;
    std::string buildTextReport() const;

    // Tablo satırı oluştur
    std::string makeRow(const DetectionResult& r) const;

    // Renk kodları (ANSI)
    static const char* COLOR_RED;
    static const char* COLOR_GREEN;
    static const char* COLOR_YELLOW;
    static const char* COLOR_CYAN;
    static const char* COLOR_RESET;
};

#endif // ANALYSIS_REPORT_H
