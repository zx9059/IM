#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QObject>
#include <QSettings>
#include <QString>

class ConfigManager : public QObject
{
    Q_OBJECT
public:
    static ConfigManager* instance();

    bool loadConfig(const QString &filePath = "config/server.conf");

    // Server
    quint16 serverPort() const;
    int maxConnections() const;

    // Database
    QString dbHost() const;
    int dbPort() const;
    QString dbName() const;
    QString dbUsername() const;
    QString dbPassword() const;

    // Image
    int imgMaxSize() const;
    int imgSliceSize() const;
    QString imgDirectory() const;

    // Message
    int msgRecallTimeout() const;

    // Security
    int maxLoginAttempts() const;
    int loginBanTime() const;
    int maxUsernameLength() const;
    int maxPasswordLength() const;
    int maxMessageLength() const;
    int maxNicknameLength() const;

private:
    explicit ConfigManager(QObject *parent = nullptr);
    ~ConfigManager();
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    QSettings *m_settings;
    static ConfigManager *m_instance;
};

#endif // CONFIGMANAGER_H
