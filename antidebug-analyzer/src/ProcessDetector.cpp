// ============================================================
// ProcessDetector.cpp — Süreç Tabanlı Tespit
// ============================================================
#include "../include/ProcessDetector.h"
#include <windows.h>
#include <tlhelp32.h>
#include <algorithm>

// Bilinen debugger süreç adları
const std::vector<std::string> ProcessDetector::KNOWN_DEBUGGERS = {
    "ollydbg.exe",    "x64dbg.exe",    "x32dbg.exe",
    "windbg.exe",     "ida.exe",       "ida64.exe",
    "idaq.exe",       "idaq64.exe",    "radare2.exe",
    "ghidra.exe",     "cheatengine.exe","cheatengine-x86_64.exe",
    "processhacker.exe","procmon.exe",  "procexp.exe",
    "immunitydebugger.exe"
};

ProcessDetector::ProcessDetector()
    : IDetector(
        "Process Detection",
        "Process Analysis",
        "Ust surecin Explorer.exe mi oldugunu ve bilinen debugger sureclerini kontrol eder"
    )
{}

DetectionResult ProcessDetector::detect() {
    return checkParentProcess();
}

std::vector<DetectionResult> ProcessDetector::detectAll() {
    return {
        checkParentProcess(),
        checkKnownDebuggers(),
        checkDebuggerWindow()
    };
}

DWORD ProcessDetector::getParentProcessId() {
    DWORD ppid    = 0;
    DWORD curPid  = GetCurrentProcessId();
    HANDLE hSnap  = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32 pe = {};
    pe.dwSize = sizeof(pe);
    if (Process32First(hSnap, &pe)) {
        do {
            if (pe.th32ProcessID == curPid) {
                ppid = pe.th32ParentProcessID;
                break;
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);
    return ppid;
}

std::string ProcessDetector::getProcessName(DWORD pid) {
    std::string name = "BILINMIYOR";
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return name;

    PROCESSENTRY32 pe = {};
    pe.dwSize = sizeof(pe);
    if (Process32First(hSnap, &pe)) {
        do {
            if (pe.th32ProcessID == pid) {
                name = pe.szExeFile;
                break;
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);
    return name;
}

// ── Teknik: Parent Process Kontrolü ─────────────────────────
DetectionResult ProcessDetector::checkParentProcess() {
    DWORD       ppid       = getParentProcessId();
    std::string parentName = getProcessName(ppid);

    // Normal başlatma: explorer.exe veya cmd.exe
    std::string lower = parentName;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    bool suspiciousParent = !(
        lower == "explorer.exe" ||
        lower == "cmd.exe"      ||
        lower == "powershell.exe" ||
        lower == "conhost.exe"  ||
        lower == "code.exe"     || // VS Code terminal
        lower == "devenv.exe"      // Visual Studio
    );

    // Bilinen debugger listesiyle de karşılaştır
    bool knownDebuggerParent = false;
    for (const auto& dbg : KNOWN_DEBUGGERS) {
        if (lower == dbg) { knownDebuggerParent = true; break; }
    }

    bool detected = knownDebuggerParent;

    return DetectionResult(
        "Parent Process Check",
        "ProcessDetector",
        detected,
        80.0,
        "Ust surec: " + parentName + " (PID: " + std::to_string(ppid) + ")" +
            (detected ? " — BILINEN DEBUGGER!" : (suspiciousParent ? " — Supheyli." : " — Normal.")),
        detected
            ? "Surecin ust sureci bilinen bir debugger uygulamasi!"
            : "Ust surec guvenilir gorunuyor.",
        detected ? ThreatLevel::HIGH : (suspiciousParent ? ThreatLevel::LOW : ThreatLevel::NONE)
    );
}

// ── Teknik: Bilinen Debugger Süreci Tarama ───────────────────
DetectionResult ProcessDetector::checkKnownDebuggers() {
    std::vector<std::string> found;
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) {
        return DetectionResult("Known Debugger Scan","ProcessDetector",false,0,"Snapshot alinamadi.","",ThreatLevel::NONE);
    }

    PROCESSENTRY32 pe = {};
    pe.dwSize = sizeof(pe);
    if (Process32First(hSnap, &pe)) {
        do {
            std::string name = pe.szExeFile;
            std::transform(name.begin(), name.end(), name.begin(), ::tolower);
            for (const auto& dbg : KNOWN_DEBUGGERS) {
                if (name == dbg) { found.push_back(pe.szExeFile); break; }
            }
        } while (Process32Next(hSnap, &pe));
    }
    CloseHandle(hSnap);

    bool detected = !found.empty();
    std::string foundList;
    for (const auto& f : found) foundList += f + " ";

    return DetectionResult(
        "Known Debugger Scan",
        "ProcessDetector",
        detected,
        90.0,
        detected
            ? "Debugger surecleri bulundu: " + foundList
            : "Bilinen debugger sureci calismiyor.",
        detected
            ? "Sisteminizde aktif debugger var! Analiz gercek olmayabilir."
            : "Supheli surec yok.",
        detected ? ThreatLevel::CRITICAL : ThreatLevel::NONE
    );
}

// ── Teknik: Debugger Penceresi Arama ─────────────────────────
DetectionResult ProcessDetector::checkDebuggerWindow() {
    // Bilinen debugger pencere sınıf adları
    const char* windowClasses[] = {
        "OLLYDBG", "WinDbgFrameClass", "ID", "idawindow",
        "Qt5QWindowIcon", "gdkWindowToplevel", nullptr
    };

    bool detected = false;
    std::string foundClass;
    for (int i = 0; windowClasses[i]; ++i) {
        if (FindWindowA(windowClasses[i], nullptr)) {
            detected   = true;
            foundClass = windowClasses[i];
            break;
        }
    }

    return DetectionResult(
        "Debugger Window Check",
        "ProcessDetector",
        detected,
        85.0,
        detected
            ? "Debugger penceresi tespit edildi! Sinif: " + foundClass
            : "Bilinen debugger penceresi bulunamadi.",
        detected
            ? "Debugger penceresi aktif — analiz ortami guvenli degil."
            : "Pencere taramasi temiz.",
        detected ? ThreatLevel::HIGH : ThreatLevel::NONE
    );
}
