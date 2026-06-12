// ============================================================
// ConsoleUI.cpp — Renkli Terminal Arayüzü Implementasyonu
// ============================================================
#include "../include/ConsoleUI.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <thread>
#include <chrono>

HANDLE ConsoleUI::s_hConsole = nullptr;

void ConsoleUI::initConsole() {
    if (!s_hConsole)
        s_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    // UTF-8 ve ANSI renk desteği
    SetConsoleOutputCP(CP_UTF8);
    DWORD mode;
    GetConsoleMode(s_hConsole, &mode);
    SetConsoleMode(s_hConsole, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void ConsoleUI::setColor(ConsoleColor fg, ConsoleColor bg) {
    initConsole();
    SetConsoleTextAttribute(s_hConsole, (WORD)(bg * 16 + fg));
}

void ConsoleUI::resetColor() {
    setColor(COL_WHITE, COL_BLACK);
}

void ConsoleUI::clearScreen() {
    system("cls");
}

void ConsoleUI::showBanner() {
    initConsole();
    setColor(COL_CYAN);
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "  ║                                                          ║\n";
    setColor(COL_WHITE);
    std::cout << "  ║   ";
    setColor(COL_YELLOW);
    std::cout << "ANTI-DEBUGGING ANALYSIS TOOL";
    setColor(COL_WHITE);
    std::cout << "  v1.0                    ║\n";
    setColor(COL_CYAN);
    std::cout << "  ║   ";
    setColor(COL_GREEN);
    std::cout << "C++ OOP Security Framework";
    setColor(COL_CYAN);
    std::cout << "                         ║\n";
    std::cout << "  ║   ";
    setColor(COL_DARK_GRAY);
    std::cout << "NTF - Nesneye Yonelik Programlama Projesi";
    setColor(COL_CYAN);
    std::cout << "         ║\n";
    std::cout << "  ║                                                          ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════════════╝\n";
    resetColor();
    std::cout << "\n";
}

void ConsoleUI::showMenu() {
    setColor(COL_WHITE);
    std::cout << "  Secenekler:\n";
    setColor(COL_CYAN);
    std::cout << "  [1] ";
    resetColor();
    std::cout << "Tam Analiz Baslat (10 teknik)\n";
    setColor(COL_CYAN);
    std::cout << "  [2] ";
    resetColor();
    std::cout << "Kategori Sec\n";
    setColor(COL_CYAN);
    std::cout << "  [3] ";
    resetColor();
    std::cout << "Raporu Goster\n";
    setColor(COL_CYAN);
    std::cout << "  [Q] ";
    resetColor();
    std::cout << "Cikis\n\n";
    setColor(COL_YELLOW);
    std::cout << "  Seciminiz: ";
    resetColor();
}

void ConsoleUI::showScanStart() {
    setColor(COL_WHITE);
    std::cout << "\n  ";
    setColor(COL_YELLOW);
    std::cout << "[*] ";
    resetColor();
    std::cout << "Detektorler yukleniyor...\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    setColor(COL_YELLOW);
    std::cout << "  [*] ";
    resetColor();
    std::cout << "Analiz baslatiliyor...\n\n";
}

void ConsoleUI::showProgress(const std::string& detectorName, int current, int total) {
    int percent = (current * 100) / total;
    setColor(COL_DARK_GRAY);
    std::cout << "  [";
    setColor(COL_CYAN);
    std::cout << std::setw(2) << current << "/" << total;
    setColor(COL_DARK_GRAY);
    std::cout << "] ";
    resetColor();
    std::cout << "Kontrol ediliyor: ";
    setColor(COL_WHITE);
    std::cout << std::left << std::setw(35) << detectorName;
    resetColor();
    drawProgressBar(percent, 20);
    std::cout << "\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(80));
}

void ConsoleUI::drawProgressBar(int percent, int width) {
    int filled = (percent * width) / 100;
    setColor(COL_DARK_GRAY);
    std::cout << " [";
    setColor(COL_GREEN);
    for (int i = 0; i < filled; ++i) std::cout << "=";
    setColor(COL_DARK_GRAY);
    for (int i = filled; i < width; ++i) std::cout << "-";
    std::cout << "] ";
    setColor(COL_YELLOW);
    std::cout << std::setw(3) << percent << "%";
    resetColor();
}

void ConsoleUI::showResult(const DetectionResult& result) {
    std::cout << "  ";
    // Durum
    if (result.isDetected) {
        setColor(COL_RED);
        std::cout << " [DETECTED] ";
    } else {
        setColor(COL_GREEN);
        std::cout << "  [CLEAN]   ";
    }
    resetColor();
    std::cout << std::left << std::setw(32) << result.techniqueName;
    // Güven oranı
    setColor(COL_DARK_GRAY);
    std::cout << " | ";
    setColor(COL_CYAN);
    std::cout << std::setw(5) << std::fixed << std::setprecision(1) << result.confidencePercent << "%";
    // Tehdit
    setColor(COL_DARK_GRAY);
    std::cout << " | ";
    if      (result.threatLevel == ThreatLevel::CRITICAL) setColor(COL_RED);
    else if (result.threatLevel == ThreatLevel::HIGH)     setColor(COL_DARK_RED);
    else if (result.threatLevel == ThreatLevel::MEDIUM)   setColor(COL_YELLOW);
    else                                                  setColor(COL_GREEN);
    std::cout << std::setw(8) << result.threatLevelStr();
    resetColor();
    std::cout << "\n";
}

void ConsoleUI::showThreatLevel(ThreatLevel level) {
    std::cout << "\n";
    showSeparator('=', 62);
    std::cout << "  GENEL TEHDIT DEGERLENDINMESI: ";
    switch (level) {
        case ThreatLevel::NONE:
            setColor(COL_GREEN);
            std::cout << "  TEMIZ  — Debugger tespit edilmedi!\n";
            break;
        case ThreatLevel::LOW:
            setColor(COL_CYAN);
            std::cout << "  DUSUK  — Zayif ipuclari tespit edildi.\n";
            break;
        case ThreatLevel::MEDIUM:
            setColor(COL_YELLOW);
            std::cout << "  ORTA   — Olasi debugger aktivitesi!\n";
            break;
        case ThreatLevel::HIGH:
            setColor(COL_DARK_RED);
            std::cout << "  YUKSEK — Debugger buyuk ihtimalle aktif!\n";
            break;
        case ThreatLevel::CRITICAL:
            setColor(COL_RED);
            std::cout << "  KRITIK — Debugger kesinlikle tespit edildi!\n";
            break;
    }
    resetColor();
    showSeparator('=', 62);
}

void ConsoleUI::showScanComplete() {
    std::cout << "\n";
    setColor(COL_GREEN);
    std::cout << "  [+] Analiz tamamlandi.\n";
    resetColor();
}

void ConsoleUI::showSeparator(char c, int len) {
    setColor(COL_DARK_GRAY);
    std::cout << "  ";
    for (int i = 0; i < len; ++i) std::cout << c;
    std::cout << "\n";
    resetColor();
}

void ConsoleUI::showError(const std::string& msg) {
    setColor(COL_RED);
    std::cout << "  [!] HATA: " << msg << "\n";
    resetColor();
}

void ConsoleUI::showInfo(const std::string& msg) {
    setColor(COL_CYAN);
    std::cout << "  [*] " << msg << "\n";
    resetColor();
}
