#ifndef CLIENTCONFIG_H
#define CLIENTCONFIG_H

#include <QObject>
#include <QSettings>
#include <QString>

class ClientConfig : public QObject
{
    Q_OBJECT
public:
    static ClientConfig* instance();

    bool loadConfig(const QString &filePath = "config/client.conf");

    // Server
    QString serverHost() const;
    quint16 serverPort() const;

    // Image
    QString imgSharedPath() const;
    QString imgCachePath() const;

    // Client
    QString deviceId() const;
    void setDeviceId(const QString &deviceId);

private:
    explicit ClientConfig(QObject *parent = nullptr);
    ~ClientConfig();
    ClientConfig(const ClientConfig&) = delete;
    ClientConfig& operator=(const ClientConfig&) = delete;

    QSettings *m_settings;
    static ClientConfig *m_instance;
};

#endif // CLIENTCONFIG_H
