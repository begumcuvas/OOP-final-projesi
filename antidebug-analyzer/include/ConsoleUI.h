#pragma once
// ============================================================
// ConsoleUI.h — Renkli Terminal Arayüzü
// Banner, progress bar, tablo yazdırma
// ============================================================
#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "DetectionResult.h"
#include <string>
#include <windows.h>

// Windows konsol renk sabitleri
enum ConsoleColor : WORD {
    COL_BLACK        = 0,
    COL_DARK_BLUE    = 1,
    COL_DARK_GREEN   = 2,
    COL_DARK_CYAN    = 3,
    COL_DARK_RED     = 4,
    COL_DARK_MAGENTA = 5,
    COL_DARK_YELLOW  = 6,
    COL_GRAY         = 7,
    COL_DARK_GRAY    = 8,
    COL_BLUE         = 9,
    COL_GREEN        = 10,
    COL_CYAN         = 11,
    COL_RED          = 12,
    COL_MAGENTA      = 13,
    COL_YELLOW       = 14,
    COL_WHITE        = 15
};

class ConsoleUI {
public:
    // Tüm UI metodları static — instance gerekmez
    static void showBanner();
    static void showProgress(const std::string& detectorName, int current, int total);
    static void showScanStart();
    static void showScanComplete();
    static void showResult(const DetectionResult& result);
    static void showThreatLevel(ThreatLevel level);
    static void showSeparator(char c = '-', int len = 60);
    static void showError(const std::string& msg);
    static void showInfo(const std::string& msg);
    static void showMenu();

    // Renk kontrol
    static void setColor(ConsoleColor fg, ConsoleColor bg = COL_BLACK);
    static void resetColor();
    static void clearScreen();

    // Progress bar (0-100)
    static void drawProgressBar(int percent, int width = 40);

private:
    ConsoleUI()  = delete;
    ~ConsoleUI() = delete;

    static HANDLE s_hConsole;
    static void   initConsole();
};

#endif // CONSOLE_UI_H
