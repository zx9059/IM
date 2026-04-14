#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include <QMutex>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QTimer>
#include <QFile>
#include <QDateTime>
#include <QUuid>
#include <QCryptographicHash>
#include <QRegularExpression>
#include "utils/ConfigManager.h"
#include "utils/Logger.h"

// 设备信息结构体
struct DeviceInfo {
    QString username;
    QString deviceId;
    QTcpSocket *socket;
    bool online;
    QDateTime loginTime;
};

// 图片传输上下文
struct ImgTransferCtx {
    QString msgId;
    QString sender;
    QString receiver;
    QString groupId;
    QString fileName;
    qint64 fileSize;
    int totalSlice;
    QMap<int, QByteArray> sliceMap;
    int receivedSlice;
    QString savePath;
    QDateTime createTime; // 用于超时清理
};

class ChatServer : public QObject
{
    Q_OBJECT
public:
    explicit ChatServer(QObject *parent = nullptr);
    ~ChatServer();

private slots:
    void onNewConnection();
    void onDisconnected();
    void onReadyRead();
    void cleanTimeoutImgCtx();

private:
    bool initServer();
    bool initDatabase();
    void initImgDir();

    void sendData(QTcpSocket *socket, const QByteArray &data);
    void parseData(QTcpSocket *socket, const QByteArray &data);

    // 用户认证
    void handleRegister(QTcpSocket *socket, const QStringList &parts);
    void handleLogin(QTcpSocket *socket, const QStringList &parts);
    void handleLogout(QTcpSocket *socket, const QStringList &parts);

    // 好友管理
    void handleFriendApply(QTcpSocket *socket, const QStringList &parts);
    void handleFriendAccept(QTcpSocket *socket, const QStringList &parts);
    void handleFriendReject(QTcpSocket *socket, const QStringList &parts);
    void handleFriendDelete(QTcpSocket *socket, const QStringList &parts);
    void handleFriendList(QTcpSocket *socket, const QStringList &parts);
    void handleFriendApplyList(QTcpSocket *socket, const QStringList &parts); // 获取好友申请列表

    // 消息处理
    void handleTextMsg(QTcpSocket *socket, const QStringList &parts);
    void handleImgReq(QTcpSocket *socket, const QStringList &parts);
    void handleImgSlice(QTcpSocket *socket, const QStringList &parts, const QByteArray &sliceData);
    void handleImgFetch(QTcpSocket *socket, const QStringList &parts);
    void handleMsgRecall(QTcpSocket *socket, const QStringList &parts);
    void handleHistoryMsg(QTcpSocket *socket, const QStringList &parts); // 历史消息查询

    // 群聊
    // 处理客户端的群列表请求
    void handleGetMyGroups(QTcpSocket *socket, const QStringList &parts);
    void handleGroupCreate(QTcpSocket *socket, const QStringList &parts);
    void handleGroupAddMember(QTcpSocket *socket, const QStringList &parts);
    void handleGroupRemoveMember(QTcpSocket *socket, const QStringList &parts); // 删除群成员
    void handleGroupQuit(QTcpSocket *socket, const QStringList &parts); // 退出群聊
    void handleGroupDismiss(QTcpSocket *socket, const QStringList &parts); // 解散群聊
    void handleGroupMsg(QTcpSocket *socket, const QStringList &parts);
    void handleGroupMemberList(QTcpSocket *socket, const QStringList &parts); // 获取群成员列表
    // 辅助函数：根据群ID获取群名（用于转发时显示）
    QString getGroupNameById(const QString &groupId);
    // 辅助函数：校验用户是否在指定群中（避免非群成员发消息）
    bool isUserInGroup(const QString &username, const QString &groupId);
    // 辅助函数：获取用户在群中的角色
    QString getUserGroupRole(const QString &username, const QString &groupId);
    // 辅助工具
    QString md5(const QString &str);
    QString genUUID();
    QList<DeviceInfo> getUserOnlineDevices(const QString &username);
    bool mergeImgSlice(const QString &msgId);
    bool isMsgCanRecall(const QString &msgId);

private:
    QTcpServer *m_server;
    QMap<QTcpSocket*, DeviceInfo> m_clients;
    QMutex m_mutex;
    QSqlDatabase m_db;
    QTimer *m_imgCleanTimer;
    QTimer *m_heartbeatTimer;
    QMap<QString, ImgTransferCtx> m_imgCtxMap;
    QMap<QTcpSocket*, QDateTime> m_lastHeartbeat;

    // 配置参数（从配置文件读取）
    quint16 m_port;
    int m_imgMaxSize;
    int m_imgSliceSize;
    QString m_imgDir;
    int m_msgRecallTimeout;
    int m_maxUsernameLength;
    int m_maxPasswordLength;
    int m_maxMessageLength;
    int m_maxNicknameLength;

    // 输入验证辅助函数
    bool validateUsername(const QString &username);
    bool validatePassword(const QString &password);
    bool validateNickname(const QString &nickname);
    bool validateMessageContent(const QString &content);

private slots:
    void checkHeartbeat();
};

#endif // CHATSERVER_H
