// ============================================================
// Logger.cpp — Singleton Logger Implementasyonu
// ============================================================
#include "../include/Logger.h"
#include <iostream>
#include <iomanip>
#include <sstream>

// Singleton instance al
Logger& Logger::getInstance() {
    static Logger instance; // Thread-safe (C++11 guarantees)
    return instance;
}

// Private constructor
Logger::Logger()
    : m_minLevel(LogLevel::INFO)
    , m_consoleOutput(true)
    , m_fileOutput(false)
{}

Logger::~Logger() {
    if (m_fileStream.is_open())
        m_fileStream.close();
}

void Logger::setLogFile(const std::string& filepath) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_fileStream.is_open())
        m_fileStream.close();
    m_fileStream.open(filepath, std::ios::app);
    m_fileOutput = m_fileStream.is_open();
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level < m_minLevel) return;

    std::lock_guard<std::mutex> lock(m_mutex);
    std::string entry = "[" + currentTimestamp() + "] [" + levelToString(level) + "] " + message;

    if (m_consoleOutput) {
        // Renk bazlı konsol çıktısı
        switch (level) {
            case LogLevel::WARNING:   std::cout << "\033[33m" << entry << "\033[0m\n"; break;
            case LogLevel::ERROR_LVL: std::cout << "\033[31m" << entry << "\033[0m\n"; break;
            case LogLevel::CRITICAL:  std::cout << "\033[35m" << entry << "\033[0m\n"; break;
            case LogLevel::DEBUG_LVL: std::cout << "\033[36m" << entry << "\033[0m\n"; break;
            default:                  std::cout << entry << "\n"; break;
        }
    }

    if (m_fileOutput && m_fileStream.is_open())
        m_fileStream << entry << "\n";
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG_LVL: return "DEBUG";
        case LogLevel::INFO:      return "INFO ";
        case LogLevel::WARNING:   return "WARN ";
        case LogLevel::ERROR_LVL: return "ERROR";
        case LogLevel::CRITICAL:  return "CRIT ";
        default:                  return "UNKN ";
    }
}

std::string Logger::currentTimestamp() {
    time_t now = time(nullptr);
    struct tm t;
    localtime_s(&t, &now);
    std::ostringstream ss;
    ss << std::setfill('0')
       << std::setw(2) << t.tm_hour << ":"
       << std::setw(2) << t.tm_min  << ":"
       << std::setw(2) << t.tm_sec;
    return ss.str();
}
