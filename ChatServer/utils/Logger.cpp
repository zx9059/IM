#include "Logger.h"
#include <QDir>
#include <QDebug>
#include <QStringConverter>

Logger* Logger::m_instance = nullptr;

Logger* Logger::instance()
{
    if (!m_instance) {
        m_instance = new Logger();
    }
    return m_instance;
}

Logger::Logger(QObject *parent) : QObject(parent),
    m_logFile(nullptr),
    m_logStream(nullptr),
    m_currentLevel(LOG_DEBUG),
    m_maxFileSize(10 * 1024 * 1024)
{
}

Logger::~Logger()
{
    if (m_logStream) {
        m_logStream->flush();
        delete m_logStream;
    }
    if (m_logFile) {
        m_logFile->close();
        delete m_logFile;
    }
}

bool Logger::init(const QString &logDir, int maxFileSize)
{
    QMutexLocker locker(&m_mutex);

    m_logDir = logDir;
    m_maxFileSize = maxFileSize;

    // 创建日志目录
    QDir dir(m_logDir);
    if (!dir.exists()) {
        if (!dir.mkpath(m_logDir)) {
            qDebug() << "创建日志目录失败：" << m_logDir;
            return false;
        }
    }

    // 打开日志文件
    QString fileName = getLogFileName();
    m_logFile = new QFile(fileName);
    if (!m_logFile->open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        qDebug() << "打开日志文件失败：" << fileName;
        delete m_logFile;
        m_logFile = nullptr;
        return false;
    }

    m_logStream = new QTextStream(m_logFile);
    m_logStream->setEncoding(QStringConverter::Utf8);

    info("日志系统初始化成功");
    return true;
}

void Logger::setLogLevel(LogLevel level)
{
    QMutexLocker locker(&m_mutex);
    m_currentLevel = level;
}

void Logger::log(LogLevel level, const QString &msg)
{
    if (level < m_currentLevel) {
        return;
    }

    if (!m_logFile || !m_logStream) {
        qDebug() << "[Logger::log] 日志系统未初始化";
        return;
    }

    // 写入日志
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString logLine = QString("[%1] [%2] %3")
                      .arg(timestamp)
                      .arg(levelToString(level))
                      .arg(msg);

    *m_logStream << logLine << "\n";
    m_logStream->flush();

    // 同时输出到控制台
    qDebug() << logLine;
}

void Logger::debug(const QString &msg)
{
    log(LOG_DEBUG, msg);
}

void Logger::info(const QString &msg)
{
    log(LOG_INFO, msg);
}

void Logger::warning(const QString &msg)
{
    log(LOG_WARNING, msg);
}

void Logger::error(const QString &msg)
{
    log(LOG_ERROR, msg);
}

void Logger::fatal(const QString &msg)
{
    log(LOG_FATAL, msg);
}

void Logger::checkAndRotateLog()
{
    if (!m_logFile) return;

    // 检查文件大小
    if (m_logFile->size() >= m_maxFileSize) {
        // 关闭当前文件
        m_logStream->flush();
        delete m_logStream;
        m_logFile->close();
        delete m_logFile;

        // 重命名旧日志文件
        QString oldFileName = getLogFileName();
        QString backupName = oldFileName + "." + QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
        QFile::rename(oldFileName, backupName);

        // 创建新日志文件
        m_logFile = new QFile(getLogFileName());
        m_logFile->open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
        m_logStream = new QTextStream(m_logFile);
        m_logStream->setEncoding(QStringConverter::Utf8);

        info("日志文件已轮转");
    }
}

QString Logger::getLogFileName()
{
    QString date = QDateTime::currentDateTime().toString("yyyyMMdd");
    return m_logDir + "server_" + date + ".log";
}

QString Logger::levelToString(LogLevel level)
{
    switch (level) {
    case LOG_DEBUG: return "DEBUG";
    case LOG_INFO: return "INFO";
    case LOG_WARNING: return "WARNING";
    case LOG_ERROR: return "ERROR";
    case LOG_FATAL: return "FATAL";
    default: return "UNKNOWN";
    }
}
