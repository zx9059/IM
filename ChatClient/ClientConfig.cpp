#include "ClientConfig.h"
#include <QDir>
#include <QDebug>

ClientConfig* ClientConfig::m_instance = nullptr;

ClientConfig* ClientConfig::instance()
{
    if (!m_instance) {
        m_instance = new ClientConfig();
    }
    return m_instance;
}

ClientConfig::ClientConfig(QObject *parent) : QObject(parent), m_settings(nullptr)
{
}

ClientConfig::~ClientConfig()
{
    delete m_settings;
}

bool ClientConfig::loadConfig(const QString &filePath)
{
    // 确保配置文件目录存在
    QFileInfo fileInfo(filePath);
    QDir dir = fileInfo.absoluteDir();
    if (!dir.exists()) {
        if (!dir.mkpath(dir.absolutePath())) {
            qDebug() << "无法创建配置目录：" << dir.absolutePath();
            return false;
        }
    }

    m_settings = new QSettings(filePath, QSettings::IniFormat, this);

    // 如果配置文件不存在，创建默认配置
    if (!QFile::exists(filePath)) {
        m_settings->setValue("Server/Host", "127.0.0.1");
        m_settings->setValue("Server/Port", 8888);
        m_settings->setValue("Image/SharedPath", "./chat_img/");
        m_settings->setValue("Image/CachePath", "./chat_img_cache/");
        m_settings->sync();
        qDebug() << "已创建默认配置文件：" << filePath;
    }

    return true;
}

QString ClientConfig::serverHost() const
{
    return m_settings ? m_settings->value("Server/Host", "127.0.0.1").toString() : "127.0.0.1";
}

quint16 ClientConfig::serverPort() const
{
    return m_settings ? m_settings->value("Server/Port", 8888).toInt() : 8888;
}

QString ClientConfig::imgSharedPath() const
{
    return m_settings ? m_settings->value("Image/SharedPath", "./chat_img/").toString() : "./chat_img/";
}

QString ClientConfig::imgCachePath() const
{
    return m_settings ? m_settings->value("Image/CachePath", "./chat_img_cache/").toString() : "./chat_img_cache/";
}

QString ClientConfig::deviceId() const
{
    return m_settings ? m_settings->value("Client/DeviceId").toString() : "";
}

void ClientConfig::setDeviceId(const QString &deviceId)
{
    if (m_settings) {
        m_settings->setValue("Client/DeviceId", deviceId);
        m_settings->sync();
    }
}
