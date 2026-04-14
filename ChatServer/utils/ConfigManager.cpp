#include "ConfigManager.h"
#include <QDebug>

ConfigManager* ConfigManager::m_instance = nullptr;

ConfigManager* ConfigManager::instance()
{
    if (!m_instance) {
        m_instance = new ConfigManager();
    }
    return m_instance;
}

ConfigManager::ConfigManager(QObject *parent) : QObject(parent), m_settings(nullptr)
{
}

ConfigManager::~ConfigManager()
{
    if (m_settings) {
        delete m_settings;
    }
}

bool ConfigManager::loadConfig(const QString &filePath)
{
    m_settings = new QSettings(filePath, QSettings::IniFormat, this);
    if (m_settings->status() != QSettings::NoError) {
        qDebug() << "加载配置文件失败：" << filePath;
        return false;
    }
    qDebug() << "配置文件加载成功：" << filePath;
    return true;
}

quint16 ConfigManager::serverPort() const
{
    return m_settings ? m_settings->value("Server/Port", 8888).toUInt() : 8888;
}

int ConfigManager::maxConnections() const
{
    return m_settings ? m_settings->value("Server/MaxConnections", 1000).toInt() : 1000;
}

QString ConfigManager::dbHost() const
{
    return m_settings ? m_settings->value("Database/Host", "127.0.0.1").toString() : "127.0.0.1";
}

int ConfigManager::dbPort() const
{
    return m_settings ? m_settings->value("Database/Port", 3306).toInt() : 3306;
}

QString ConfigManager::dbName() const
{
    return m_settings ? m_settings->value("Database/Database", "qt_chat_db").toString() : "qt_chat_db";
}

QString ConfigManager::dbUsername() const
{
    return m_settings ? m_settings->value("Database/Username", "root").toString() : "root";
}

QString ConfigManager::dbPassword() const
{
    return m_settings ? m_settings->value("Database/Password", "zhuxu9059").toString() : "zhuxu9059";
}

int ConfigManager::imgMaxSize() const
{
    return m_settings ? m_settings->value("Image/MaxSize", 10 * 1024 * 1024).toInt() : 10 * 1024 * 1024;
}

int ConfigManager::imgSliceSize() const
{
    return m_settings ? m_settings->value("Image/SliceSize", 4 * 1024).toInt() : 4 * 1024;
}

QString ConfigManager::imgDirectory() const
{
    return m_settings ? m_settings->value("Image/Directory", "./chat_img/").toString() : "./chat_img/";
}

int ConfigManager::msgRecallTimeout() const
{
    return m_settings ? m_settings->value("Message/RecallTimeout", 600).toInt() : 600;
}

int ConfigManager::maxLoginAttempts() const
{
    return m_settings ? m_settings->value("Security/MaxLoginAttempts", 5).toInt() : 5;
}

int ConfigManager::loginBanTime() const
{
    return m_settings ? m_settings->value("Security/LoginBanTime", 300).toInt() : 300;
}

int ConfigManager::maxUsernameLength() const
{
    return m_settings ? m_settings->value("Security/MaxUsernameLength", 32).toInt() : 32;
}

int ConfigManager::maxPasswordLength() const
{
    return m_settings ? m_settings->value("Security/MaxPasswordLength", 128).toInt() : 128;
}

int ConfigManager::maxMessageLength() const
{
    return m_settings ? m_settings->value("Security/MaxMessageLength", 4096).toInt() : 4096;
}

int ConfigManager::maxNicknameLength() const
{
    return m_settings ? m_settings->value("Security/MaxNicknameLength", 64).toInt() : 64;
}
