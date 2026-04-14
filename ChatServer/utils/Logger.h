#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QMutex>
#include <QDateTime>
#include <QString>

enum LogLevel {
    LOG_DEBUG = 0,
    LOG_INFO = 1,
    LOG_WARNING = 2,
    LOG_ERROR = 3,
    LOG_FATAL = 4
};

class Logger : public QObject
{
    Q_OBJECT
public:
    static Logger* instance();

    bool init(const QString &logDir = "./logs/", int maxFileSize = 10 * 1024 * 1024);
    void setLogLevel(LogLevel level);

    void debug(const QString &msg);
    void info(const QString &msg);
    void warning(const QString &msg);
    void error(const QString &msg);
    void fatal(const QString &msg);

    void log(LogLevel level, const QString &msg);

private:
    explicit Logger(QObject *parent = nullptr);
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void checkAndRotateLog();
    QString getLogFileName();
    QString levelToString(LogLevel level);

    QFile *m_logFile;
    QTextStream *m_logStream;
    QMutex m_mutex;
    LogLevel m_currentLevel;
    QString m_logDir;
    int m_maxFileSize;
    static Logger *m_instance;
};

// 便捷宏
#define LOG_DEBUG(msg) Logger::instance()->debug(msg)
#define LOG_INFO(msg) Logger::instance()->info(msg)
#define LOG_WARNING(msg) Logger::instance()->warning(msg)
#define LOG_ERROR(msg) Logger::instance()->error(msg)
#define LOG_FATAL(msg) Logger::instance()->fatal(msg)

#endif // LOGGER_H
