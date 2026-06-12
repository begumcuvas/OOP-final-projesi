// ============================================================
// AnalysisReport.cpp — Rapor Üretici Implementasyonu
// ============================================================
#include "../include/AnalysisReport.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <windows.h>

// ANSI renk kodları
const char* AnalysisReport::COLOR_RED    = "\033[31m";
const char* AnalysisReport::COLOR_GREEN  = "\033[32m";
const char* AnalysisReport::COLOR_YELLOW = "\033[33m";
const char* AnalysisReport::COLOR_CYAN   = "\033[36m";
const char* AnalysisReport::COLOR_RESET  = "\033[0m";

AnalysisReport::AnalysisReport(const std::vector<DetectionResult>& results)
    : m_results(results)
{}

// ── Konsola Yazdır ────────────────────────────────────────────
void AnalysisReport::printToConsole() const {
    // ANSI desteği aç
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    std::cout << buildHeader();
    std::cout << buildTable();
    std::cout << buildFooter();
}

// ── Dosyaya Kaydet ────────────────────────────────────────────
bool AnalysisReport::saveToFile(const std::string& filepath) const {
    std::ofstream f(filepath);
    if (!f.is_open()) return false;
    f << buildTextReport();
    return true;
}

// ── Header ───────────────────────────────────────────────────
std::string AnalysisReport::buildHeader() const {
    std::ostringstream ss;
    ss << "\n" << COLOR_CYAN;
    ss << "  ╔══════════════════════════════════════════════════════════════╗\n";
    ss << "  ║" << COLOR_YELLOW << "                   ANALIZ SONUCLARI                          " << COLOR_CYAN << "║\n";
    ss << "  ╠══════════════════════════════════════════════════════════════╣\n";
    ss << "  ║  " << COLOR_RESET << std::left << std::setw(20) << "Teknik"
       << std::setw(14) << "Sonuc"
       << std::setw(10) << "Guven"
       << std::setw(10) << "Tehdit"
       << std::setw(8)  << "Sure(us)"
       << COLOR_CYAN << "║\n";
    ss << "  ╠══════════════════════════════════════════════════════════════╣\n";
    ss << COLOR_RESET;
    return ss.str();
}

// ── Tablo Satırları ───────────────────────────────────────────
std::string AnalysisReport::buildTable() const {
    std::ostringstream ss;
    for (const auto& r : m_results)
        ss << makeRow(r);
    return ss.str();
}

std::string AnalysisReport::makeRow(const DetectionResult& r) const {
    std::ostringstream ss;
    ss << "  " << COLOR_CYAN << "║" << COLOR_RESET << "  ";
    ss << std::left << std::setw(22) << r.techniqueName.substr(0, 22);

    if (r.isDetected) {
        ss << COLOR_RED << std::setw(12) << "[DETECTED]" << COLOR_RESET;
    } else {
        ss << COLOR_GREEN << std::setw(12) << "[CLEAN]" << COLOR_RESET;
    }

    ss << COLOR_CYAN << std::setw(8) << std::fixed << std::setprecision(1)
       << r.confidencePercent << "%" << COLOR_RESET;

    const char* tColor = COLOR_GREEN;
    if      (r.threatLevel == ThreatLevel::CRITICAL) tColor = COLOR_RED;
    else if (r.threatLevel == ThreatLevel::HIGH)     tColor = "\033[91m";
    else if (r.threatLevel == ThreatLevel::MEDIUM)   tColor = COLOR_YELLOW;

    ss << tColor << std::setw(10) << r.threatLevelStr() << COLOR_RESET;
    ss << std::setw(6) << r.executionTimeUs << "us";
    ss << COLOR_CYAN << "  ║\n" << COLOR_RESET;

    // Açıklama satırı (kısa)
    std::string desc = r.description.substr(0, 55);
    ss << "  " << COLOR_CYAN << "║" << COLOR_RESET;
    ss << "    " << "\033[90m" << std::left << std::setw(57) << desc
       << COLOR_CYAN << " ║\n" << COLOR_RESET;
    ss << "  " << COLOR_CYAN << "╠══════════════════════════════════════════════════════════════╣\n" << COLOR_RESET;
    return ss.str();
}

// ── Footer ───────────────────────────────────────────────────
std::string AnalysisReport::buildFooter() const {
    std::ostringstream ss;
    ThreatLevel overall = getOverallThreatLevel();
    double      risk    = getRiskScore();

    ss << "  " << COLOR_CYAN << "╠══════════════════════════════════════════════════════════════╣\n";
    ss << "  ║" << COLOR_RESET
       << "  Toplam Kontrol : " << std::setw(4) << getTotalChecks()
       << "   Tespit Edilen: " << std::setw(3) << getDetectedCount()
       << "   Temiz: " << std::setw(3) << getCleanCount()
       << "   Risk: " << std::setw(5) << std::fixed << std::setprecision(1) << risk << "/10"
       << COLOR_CYAN << "   ║\n";
    ss << "  ╚══════════════════════════════════════════════════════════════╝\n"
       << COLOR_RESET;
    return ss.str();
}

// ── Text Rapor (Dosya için) ───────────────────────────────────
std::string AnalysisReport::buildTextReport() const {
    std::ostringstream ss;
    ss << "================================================\n";
    ss << "ANTI-DEBUGGING ANALYSIS REPORT\n";
    ss << "C++ OOP Security Tool — NTF Project\n";
    ss << "================================================\n\n";

    for (const auto& r : m_results) {
        ss << "Teknik      : " << r.techniqueName    << "\n";
        ss << "Sinif       : " << r.detectorClass    << "\n";
        ss << "Sonuc       : " << r.statusStr()      << "\n";
        ss << "Guven       : " << std::fixed << std::setprecision(1) << r.confidencePercent << "%\n";
        ss << "Tehdit      : " << r.threatLevelStr() << "\n";
        ss << "Aciklama    : " << r.description      << "\n";
        ss << "Sure (us)   : " << r.executionTimeUs  << "\n";
        ss << "-------------------------------------------\n";
    }

    ss << "\nOZET\n";
    ss << "Toplam Kontrol  : " << getTotalChecks()   << "\n";
    ss << "Tespit Edilen   : " << getDetectedCount() << "\n";
    ss << "Temiz           : " << getCleanCount()    << "\n";
    ss << "Risk Skoru      : " << std::fixed << std::setprecision(2) << getRiskScore() << "/10\n";
    ss << "Tehdit Seviyesi : " << getOverallThreatStr() << "\n";
    return ss.str();
}

// ── Özet String ──────────────────────────────────────────────
std::string AnalysisReport::generateSummary() const {
    return "Kontrol: " + std::to_string(getTotalChecks()) +
           " | Tespit: " + std::to_string(getDetectedCount()) +
           " | Risk: " + std::to_string((int)getRiskScore()) + "/10" +
           " | Seviye: " + getOverallThreatStr();
}

// ── Risk Skoru (0-10) ─────────────────────────────────────────
double AnalysisReport::getRiskScore() const {
    if (m_results.empty()) return 0.0;
    double score = 0.0;
    for (const auto& r : m_results) {
        if (r.isDetected) {
            score += (double)r.threatLevel * (r.confidencePercent / 100.0);
        }
    }
    return std::min(10.0, score);
}

ThreatLevel AnalysisReport::getOverallThreatLevel() const {
    ThreatLevel max = ThreatLevel::NONE;
    for (const auto& r : m_results)
        if (r.threatLevel > max) max = r.threatLevel;
    return max;
}

std::string AnalysisReport::getOverallThreatStr() const {
    switch (getOverallThreatLevel()) {
        case ThreatLevel::NONE:     return "NONE (Temiz)";
        case ThreatLevel::LOW:      return "LOW (Dusuk)";
        case ThreatLevel::MEDIUM:   return "MEDIUM (Orta)";
        case ThreatLevel::HIGH:     return "HIGH (Yuksek)";
        case ThreatLevel::CRITICAL: return "CRITICAL (Kritik)";
        default: return "UNKNOWN";
    }
}

int AnalysisReport::getTotalChecks()   const { return (int)m_results.size(); }
int AnalysisReport::getDetectedCount() const {
    return (int)std::count_if(m_results.begin(), m_results.end(), [](const DetectionResult& r){ return r.isDetected; });
}
int AnalysisReport::getCleanCount() const {
    return getTotalChecks() - getDetectedCount();
}
