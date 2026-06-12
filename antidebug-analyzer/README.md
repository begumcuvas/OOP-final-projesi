# Anti-Debugging Analysis Tool
## C++ OOP Security Framework

Nesneye Yönelik Programlama (OOP) ilkeleriyle geliştirilmiş, Windows ortamında anti-debugging tekniklerini analiz eden güvenlik aracı.

---

## Proje Yapısı

```
antidebug-analyzer/
├── include/              ← Header dosyaları
│   ├── IDetector.h       ← Soyut taban sınıfı (Abstract Base)
│   ├── DetectionResult.h ← Sonuç veri yapısı
│   ├── APIDetector.h
│   ├── PEBDetector.h
│   ├── HeapDetector.h
│   ├── TimingDetector.h
│   ├── HardwareDetector.h
│   ├── ProcessDetector.h
│   ├── ExceptionDetector.h
│   ├── DetectionEngine.h
│   ├── DetectorFactory.h
│   ├── AnalysisReport.h
│   ├── Logger.h
│   └── ConsoleUI.h
└── src/                  ← Kaynak dosyaları
    ├── APIDetector.cpp
    ├── PEBDetector.cpp
    ├── HeapDetector.cpp
    ├── TimingDetector.cpp
    ├── HardwareDetector.cpp
    ├── ProcessDetector.cpp
    ├── ExceptionDetector.cpp
    ├── DetectionEngine.cpp
    ├── DetectorFactory.cpp
    ├── AnalysisReport.cpp
    ├── Logger.cpp
    ├── ConsoleUI.cpp
    └── main.cpp
```

---

## Derleme

### Visual Studio (Önerilen)
1. Yeni "Empty C++ Project" oluştur
2. Tüm `.h` dosyalarını `include/` klasörüne, `.cpp` dosyalarını `src/` klasörüne ekle
3. Project Properties → General → Platform: **x64**
4. Project Properties → C/C++ → Language Standard: **C++17**
5. **Build → Build Solution** (F7)

### MinGW / g++
```bash
g++ -std=c++17 -Wall -O2 ^
  src/Logger.cpp src/ConsoleUI.cpp ^
  src/APIDetector.cpp src/PEBDetector.cpp src/HeapDetector.cpp ^
  src/TimingDetector.cpp src/HardwareDetector.cpp ^
  src/ProcessDetector.cpp src/ExceptionDetector.cpp ^
  src/DetectionEngine.cpp src/DetectorFactory.cpp ^
  src/AnalysisReport.cpp src/main.cpp ^
  -I include -o antidebug_analyzer.exe
```

---

## OOP İlkeleri

| İlke | Uygulama |
|------|----------|
| **Soyutlama** | `IDetector` saf sanal sınıf, `detect()` pure virtual |
| **Kalıtım** | 7 sınıf `IDetector`'dan türetilmiş |
| **Çok Biçimlilik** | `vector<unique_ptr<IDetector>>` ile runtime dispatch |
| **Kapsülleme** | Private üyeler, public interface |
| **Factory Pattern** | `DetectorFactory::create()` |
| **Singleton** | `Logger::getInstance()` |
| **RAII** | `unique_ptr` ile otomatik kaynak yönetimi |

---

## Tespit Edilen Teknikler (14 Kontrol)

| # | Teknik | Sınıf |
|---|--------|-------|
| 1 | IsDebuggerPresent | APIDetector |
| 2 | CheckRemoteDebuggerPresent | APIDetector |
| 3 | PEB BeingDebugged | PEBDetector |
| 4 | NtQueryInformationProcess | PEBDetector |
| 5 | PEB NtGlobalFlag | PEBDetector |
| 6 | Heap Flags | HeapDetector |
| 7 | Heap ForceFlags | HeapDetector |
| 8 | NtGlobalFlag (Heap) | HeapDetector |
| 9 | RDTSC Timing Attack | TimingDetector |
| 10 | GetTickCount Delta | TimingDetector |
| 11 | QueryPerformanceCounter | TimingDetector |
| 12 | Hardware Breakpoints DR0-DR3 | HardwareDetector |
| 13 | Parent/Known Debugger Process | ProcessDetector |
| 14 | OutputDebugString / CloseHandle SEH | ExceptionDetector |

---

## Çıktı Dosyaları
- `analysis_report.txt` — Detaylı analiz raporu
- `analysis_log.txt` — Sistem logu
