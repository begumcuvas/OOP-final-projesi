#pragma once
// ============================================================
// Logger.h — Singleton Logger Sınıfı
// Hem konsola hem dosyaya log yazar
// ============================================================
#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <ctime>

enum class LogLevel {
    DEBUG_LVL = 0,
    INFO      = 1,
    WARNING   = 2,
    ERROR_LVL = 3,
    CRITICAL  = 4
};

class Logger {
public:
    // Singleton erişim — tek instance döner
    static Logger& getInstance();

    // Kopyalama/atama yasaklı (Singleton)
    Logger(const Logger&)            = delete;
    Logger& operator=(const Logger&) = delete;

    void log(LogLevel level, const std::string& message);
    void info    (const std::string& msg) { log(LogLevel::INFO,      msg); }
    void warning (const std::string& msg) { log(LogLevel::WARNING,   msg); }
    void error   (const std::string& msg) { log(LogLevel::ERROR_LVL, msg); }
    void critical(const std::string& msg) { log(LogLevel::CRITICAL,  msg); }
    void debug   (const std::string& msg) { log(LogLevel::DEBUG_LVL, msg); }

    void setLogFile(const std::string& filepath);
    void setMinLevel(LogLevel level) { m_minLevel = level; }
    void setConsoleOutput(bool enable) { m_consoleOutput = enable; }

private:
    Logger();
    ~Logger();

    std::string    levelToString(LogLevel level);
    std::string    currentTimestamp();

    std::ofstream  m_fileStream;
    std::mutex     m_mutex;
    LogLevel       m_minLevel;
    bool           m_consoleOutput;
    bool           m_fileOutput;
};

// Kısayol makro
#define LOG_INFO(msg)  Logger::getInstance().info(msg)
#define LOG_WARN(msg)  Logger::getInstance().warning(msg)
#define LOG_ERR(msg)   Logger::getInstance().error(msg)

#endif // LOGGER_H
