// ============================================================
// main.cpp — Anti-Debugging Analysis Tool
// C++ OOP Security Framework — Giriş Noktası
// ============================================================
#include "../include/ConsoleUI.h"
#include "../include/DetectionEngine.h"
#include "../include/DetectorFactory.h"
#include "../include/AnalysisReport.h"
#include "../include/Logger.h"
#include <iostream>
#include <string>
#include <windows.h>

// ── Forward Declarations ──────────────────────────────────────
void runFullAnalysis();
void runCategoryMenu();
void showAbout();

// ── Giriş Noktası ─────────────────────────────────────────────
int main() {
    // Logger başlat
    Logger::getInstance().setLogFile("analysis_log.txt");
    Logger::getInstance().setMinLevel(LogLevel::INFO);

    // Windows konsol UTF-8
    SetConsoleOutputCP(CP_UTF8);

    ConsoleUI::clearScreen();
    ConsoleUI::showBanner();

    bool running = true;
    while (running) {
        ConsoleUI::showMenu();

        char choice;
        std::cin >> choice;
        choice = (char)toupper(choice);

        switch (choice) {
            case '1':
                runFullAnalysis();
                break;
            case '2':
                runCategoryMenu();
                break;
            case '3':
                showAbout();
                break;
            case 'Q':
                running = false;
                break;
            default:
                ConsoleUI::showError("Gecersiz secim. Tekrar deneyin.");
        }

        if (running && choice != 'Q') {
            std::cout << "\n  Devam etmek icin Enter'a basin...";
            std::cin.ignore();
            std::cin.get();
            ConsoleUI::clearScreen();
            ConsoleUI::showBanner();
        }
    }

    ConsoleUI::setColor(COL_CYAN);
    std::cout << "\n  Analiz araci kapatiliyor. Iyi gunler!\n\n";
    ConsoleUI::resetColor();
    return 0;
}

// ── Tam Analiz ────────────────────────────────────────────────
void runFullAnalysis() {
    ConsoleUI::showScanStart();

    // ── DetectorFactory ile tüm detektörleri oluştur (Factory Pattern)
    DetectionEngine engine;
    auto detectors = DetectorFactory::createAll();

    // ── DetectionEngine'e ekle (unique_ptr ile ownership transfer)
    int total = (int)detectors.size();
    // Toplam alt-teknik sayısı
    int totalTechniques = 14; // 2+3+3+3+1+3+2

    for (auto& det : detectors)
        engine.addDetector(std::move(det));

    // ── Progress callback ayarla
    int current = 0;
    engine.setProgressCallback([&](const std::string& name, int cur, int tot) {
        if (cur > 0) ConsoleUI::showProgress(name, cur, tot);
    });

    ConsoleUI::showInfo("7 detektor, " + std::to_string(totalTechniques) + " teknik taranacak...\n");

    // ── Tüm tespitleri çalıştır (Polimorfik dispatch)
    auto results = engine.runAll();

    ConsoleUI::showScanComplete();
    ConsoleUI::showSeparator('=', 62);

    // ── Sonuç satırlarını yazdır
    std::cout << "\n";
    for (const auto& r : results)
        ConsoleUI::showResult(r);

    // ── Rapor oluştur
    AnalysisReport report(results);
    std::cout << "\n";
    report.printToConsole();

    // ── Genel tehdit seviyesi
    ConsoleUI::showThreatLevel(report.getOverallThreatLevel());

    // ── Dosyaya kaydet
    if (report.saveToFile("analysis_report.txt")) {
        ConsoleUI::showInfo("Rapor kaydedildi: analysis_report.txt");
    }

    LOG_INFO("Analiz tamamlandi: " + report.generateSummary());
}

// ── Kategori Menüsü ───────────────────────────────────────────
void runCategoryMenu() {
    ConsoleUI::showSeparator('-', 62);
    ConsoleUI::setColor(COL_YELLOW);
    std::cout << "  Kategori Secin:\n";
    ConsoleUI::resetColor();
    std::cout << "  [1] Windows API\n"
              << "  [2] Memory Analysis (PEB + Heap)\n"
              << "  [3] Timing Attack\n"
              << "  [4] CPU Debug Registers\n"
              << "  [5] Process Analysis\n"
              << "  [6] SEH / Exception\n\n";
    ConsoleUI::setColor(COL_YELLOW);
    std::cout << "  Seciminiz: ";
    ConsoleUI::resetColor();

    char c;
    std::cin >> c;

    DetectionEngine engine;
    switch (c) {
        case '1': engine.addDetector(DetectorFactory::create(DetectorType::API_DETECTOR));       break;
        case '2':
            engine.addDetector(DetectorFactory::create(DetectorType::PEB_DETECTOR));
            engine.addDetector(DetectorFactory::create(DetectorType::HEAP_DETECTOR));
            break;
        case '3': engine.addDetector(DetectorFactory::create(DetectorType::TIMING_DETECTOR));    break;
        case '4': engine.addDetector(DetectorFactory::create(DetectorType::HARDWARE_DETECTOR));  break;
        case '5': engine.addDetector(DetectorFactory::create(DetectorType::PROCESS_DETECTOR));   break;
        case '6': engine.addDetector(DetectorFactory::create(DetectorType::EXCEPTION_DETECTOR)); break;
        default:
            ConsoleUI::showError("Gecersiz secim.");
            return;
    }

    std::cout << "\n";
    auto results = engine.runAll();
    for (const auto& r : results)
        ConsoleUI::showResult(r);

    AnalysisReport report(results);
    ConsoleUI::showThreatLevel(report.getOverallThreatLevel());
}

// ── Hakkında ─────────────────────────────────────────────────
void showAbout() {
    ConsoleUI::showSeparator('=', 62);
    ConsoleUI::setColor(COL_CYAN);
    std::cout << "\n  ANTI-DEBUGGING ANALYSIS TOOL v1.0\n";
    ConsoleUI::setColor(COL_WHITE);
    std::cout << "  C++ OOP Security Framework\n\n";
    ConsoleUI::resetColor();

    std::cout << "  Detektor Sinif Hiyerarsisi:\n";
    ConsoleUI::setColor(COL_YELLOW);
    std::cout << "  IDetector (Abstract Base)\n";
    ConsoleUI::setColor(COL_GREEN);
    std::cout << "  ├── APIDetector       : IsDebuggerPresent, CheckRemoteDebugger\n"
              << "  ├── PEBDetector       : BeingDebugged, NtQueryInfoProcess\n"
              << "  ├── HeapDetector      : NtGlobalFlag, ForceFlags\n"
              << "  ├── TimingDetector    : RDTSC, GetTickCount, QPC\n"
              << "  ├── HardwareDetector  : DR0-DR3 Debug Registers\n"
              << "  ├── ProcessDetector   : Parent/Known Debuggers/Window\n"
              << "  └── ExceptionDetector : OutputDebugStr, CloseHandle, SEH\n\n";
    ConsoleUI::resetColor();

    std::cout << "  OOP Ilkeleri:\n";
    std::cout << "  • Soyutlama    : IDetector saf sanal sinif\n"
              << "  • Kalitim      : 7 turemis detektor sinifi\n"
              << "  • Cok Bicimlilik: vector<unique_ptr<IDetector>>\n"
              << "  • Kapsulleme   : Private/Public interface\n"
              << "  • Factory      : DetectorFactory::create()\n"
              << "  • Singleton    : Logger::getInstance()\n"
              << "  • RAII         : unique_ptr kaynak yonetimi\n\n";
    ConsoleUI::showSeparator('=', 62);
}
