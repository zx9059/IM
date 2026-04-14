#include "ChatServer.h"
#include <QDebug>
#include <QDir>
#include <QDateTime>
#include<QSqlError>

ChatServer::ChatServer(QObject *parent) : QObject(parent)
{
    // 初始化日志系统
    if (!Logger::instance()->init("./logs/")) {
        qDebug() << "日志系统初始化失败，将继续运行";
    }
    LOG_INFO("============================================");
    LOG_INFO("ChatServer 启动中...");

    // 加载配置文件
    ConfigManager *config = ConfigManager::instance();
    if (!config->loadConfig()) {
        LOG_WARNING("无法加载配置文件，使用默认配置");
    } else {
        LOG_INFO("配置文件加载成功");
    }

    // 从配置读取参数
    m_port = config->serverPort();
    m_imgMaxSize = config->imgMaxSize();
    m_imgSliceSize = config->imgSliceSize();
    m_imgDir = config->imgDirectory();
    m_msgRecallTimeout = config->msgRecallTimeout();
    m_maxUsernameLength = config->maxUsernameLength();
    m_maxPasswordLength = config->maxPasswordLength();
    m_maxMessageLength = config->maxMessageLength();
    m_maxNicknameLength = config->maxNicknameLength();

    LOG_INFO(QString("配置参数：端口=%1，图片最大=%2MB，消息撤回超时=%3秒")
             .arg(m_port).arg(m_imgMaxSize/1024/1024).arg(m_msgRecallTimeout));

    m_server = new QTcpServer(this);
    m_imgCleanTimer = new QTimer(this);
    m_heartbeatTimer = new QTimer(this);

    if (initServer()) {
        // 尝试初始化数据库，失败不退出（仅用于测试）
        if (initDatabase()) {
            LOG_INFO("数据库连接成功");
        } else {
            LOG_WARNING("数据库连接失败，服务端将以无数据库模式运行（仅用于测试）");
        }
        initImgDir();
        LOG_INFO(QString("服务端启动成功，监听端口：%1").arg(m_port));
    } else {
        LOG_FATAL("服务端启动失败！");
        exit(1);
    }

    // 图片清理定时器（30分钟）
    m_imgCleanTimer->setInterval(30 * 60 * 1000);
    connect(m_imgCleanTimer, &QTimer::timeout, this, &ChatServer::cleanTimeoutImgCtx);
    m_imgCleanTimer->start();

    // 心跳检测定时器（30秒）
    m_heartbeatTimer->setInterval(30 * 1000);
    connect(m_heartbeatTimer, &QTimer::timeout, this, &ChatServer::checkHeartbeat);
    m_heartbeatTimer->start();

    LOG_INFO("所有定时器已启动");
    LOG_INFO("============================================");
}

ChatServer::~ChatServer()
{
    QList<QTcpSocket*> sockets = m_clients.keys();
    for (QTcpSocket *sock : sockets) {
        sock->disconnectFromHost();
        sock->deleteLater();
    }

    if (m_db.isOpen()) m_db.close();
    m_imgCleanTimer->stop();
    m_heartbeatTimer->stop();
    m_server->close();
}

bool ChatServer::initServer()
{
    // 尝试监听指定端口，如果被占用则尝试其他端口
    quint16 originalPort = m_port;
    if (!m_server->listen(QHostAddress::Any, m_port)) {
        qDebug() << "TCP监听端口" << m_port << "失败：" << m_server->errorString();
        qDebug() << "尝试其他端口...";

        // 尝试 8888-8898 范围内的端口
        for (quint16 port = 8888; port <= 8898; ++port) {
            if (m_server->listen(QHostAddress::Any, port)) {
                m_port = port;
                qDebug() << "成功监听端口：" << m_port;
                break;
            }
        }

        if (!m_server->isListening()) {
            qDebug() << "所有端口都监听失败！";
            return false;
        }
    }
    connect(m_server, &QTcpServer::newConnection, this, &ChatServer::onNewConnection);
    return true;
}

bool ChatServer::initDatabase()
{
    ConfigManager *config = ConfigManager::instance();

    m_db = QSqlDatabase::addDatabase("QMYSQL");
    if (!m_db.isValid()) {
        qDebug() << "MySQL驱动加载失败！";
        return false;
    }

    m_db.setHostName(config->dbHost());
    m_db.setDatabaseName(config->dbName());
    m_db.setUserName(config->dbUsername());
    m_db.setPassword(config->dbPassword());
    m_db.setPort(config->dbPort());

    if (!m_db.open()) {
        qDebug() << "MySQL连接失败：" << m_db.lastError().text();
        return false;
    }
    return true;
}

void ChatServer::initImgDir()
{
    QDir dir(m_imgDir);
    if (!dir.exists()) {
        dir.mkpath(m_imgDir);
        qDebug() << "图片目录创建成功：" << m_imgDir;
    }
}

void ChatServer::onNewConnection()
{
    QTcpSocket *socket = m_server->nextPendingConnection();
    if (!socket) return;

    connect(socket, &QTcpSocket::disconnected, this, &ChatServer::onDisconnected);
    connect(socket, &QTcpSocket::readyRead, this, &ChatServer::onReadyRead);

    DeviceInfo info;
    info.username = "";
    info.deviceId = "";
    info.socket = socket;
    info.online = false;
    info.loginTime = QDateTime();

    QMutexLocker locker(&m_mutex);
    m_clients.insert(socket, info);
    m_lastHeartbeat.insert(socket, QDateTime::currentDateTime());

    LOG_INFO(QString("新客户端连接：%1").arg(socket->peerAddress().toString()));
}

void ChatServer::onDisconnected()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    QMutexLocker locker(&m_mutex);
    if (m_clients.contains(socket)) {
        // 获取断开设备的用户和设备ID
        DeviceInfo info = m_clients.value(socket);
        QString username = info.username;
        QString devId = info.deviceId;

        // 更新数据库在线状态
        QSqlQuery query(m_db);
        query.prepare("UPDATE user_device SET online_status=0, logout_time=NOW() WHERE username=:user AND device_id=:dev");
        query.bindValue(":user", username);
        query.bindValue(":dev", devId);
        query.exec();

        // 服务器日志记录
        LOG_INFO(QString("客户端断开：用户=%1，设备ID=%2").arg(username).arg(devId));

        // 移除内存中的记录
        m_clients.remove(socket);
        m_lastHeartbeat.remove(socket);
    }

    socket->deleteLater();
}
void ChatServer::sendData(QTcpSocket *socket, const QByteArray &data)
{
    if (!socket || !socket->isOpen()) return;

    quint32 len = data.size();
    QByteArray sendData;
    sendData.append((const char*)&len, sizeof(quint32));
    sendData.append(data);
    socket->write(sendData);
}

void ChatServer::onReadyRead()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket || !m_clients.contains(socket)) return;

    static QMap<QTcpSocket*, QByteArray> bufferMap;
    QByteArray &buffer = bufferMap[socket];
    buffer.append(socket->readAll());

    while (buffer.size() >= sizeof(quint32)) {
        quint32 dataLen = 0;
        memcpy(&dataLen, buffer.constData(), sizeof(quint32));
        if (buffer.size() < sizeof(quint32) + dataLen) break;

        QByteArray realData = buffer.mid(sizeof(quint32), dataLen);
        buffer.remove(0, sizeof(quint32) + dataLen);

        parseData(socket, realData);
    }
}

void ChatServer::parseData(QTcpSocket *socket, const QByteArray &data)
{
    QString dataStr = QString::fromUtf8(data).trimmed();
    QStringList parts = dataStr.split('|');
    if (parts.isEmpty()) return;

    QString cmd = parts[0];
    qDebug() << "接收指令：" << cmd;

    if (cmd == "get_my_groups") {handleGetMyGroups(socket, parts);}
    else if (cmd == "register") handleRegister(socket, parts);
    else if (cmd == "login") handleLogin(socket, parts);
    else if (cmd == "logout") handleLogout(socket, parts);
    else if (cmd == "friend_apply") handleFriendApply(socket, parts);
    else if (cmd == "friend_accept") handleFriendAccept(socket, parts);
    else if (cmd == "friend_reject") handleFriendReject(socket, parts);
    else if (cmd == "friend_delete") handleFriendDelete(socket, parts);
    else if (cmd == "friend_list") handleFriendList(socket, parts);
    else if (cmd == "friend_apply_list") handleFriendApplyList(socket, parts);
    else if (cmd == "text_msg") handleTextMsg(socket, parts);
    else if (cmd == "img_req") handleImgReq(socket, parts);
    else if (cmd == "img_fetch") handleImgFetch(socket, parts);
    else if (cmd == "img_slice") {
        int splitIdx = data.indexOf('\n');
        QStringList cmdParts = QString::fromUtf8(data.left(splitIdx)).split('|');
        QByteArray sliceData = data.mid(splitIdx + 1);
        handleImgSlice(socket, cmdParts, sliceData);
    }
    else if (cmd == "msg_recall") handleMsgRecall(socket, parts);
    else if (cmd == "history_msg") handleHistoryMsg(socket, parts);
    else if (cmd == "group_create") handleGroupCreate(socket, parts);
    else if (cmd == "group_add") handleGroupAddMember(socket, parts);
    else if (cmd == "group_remove") handleGroupRemoveMember(socket, parts);
    else if (cmd == "group_quit") handleGroupQuit(socket, parts);
    else if (cmd == "group_dismiss") handleGroupDismiss(socket, parts);
    else if (cmd == "group_msg") handleGroupMsg(socket, parts);
    else if (cmd == "group_members") handleGroupMemberList(socket, parts);
    else if (cmd == "ping") {
        // 心跳响应
        m_lastHeartbeat[socket] = QDateTime::currentDateTime();
        sendData(socket, "pong");
    }
    else sendData(socket, QString("error|未知指令：%1").arg(cmd).toUtf8());
}

// 注册逻辑
void ChatServer::handleRegister(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 3) {
        sendData(socket, QString("register_reply|failed|用户名/密码不能为空").toUtf8());
        return;
    }
    QString user = parts[1];
    QString pwd = parts[2];
    QString nick = parts.size() >=4 ? parts[3] : "默认昵称";

    // 输入验证
    if (!validateUsername(user)) {
        sendData(socket, QString("register_reply|failed|用户名格式错误（只允许字母、数字、下划线，长度1-%1）").arg(m_maxUsernameLength).toUtf8());
        return;
    }
    if (!validatePassword(pwd)) {
        sendData(socket, QString("register_reply|failed|密码格式错误（长度1-%1）").arg(m_maxPasswordLength).toUtf8());
        return;
    }
    if (!validateNickname(nick)) {
        sendData(socket, QString("register_reply|failed|昵称格式错误（长度1-%1）").arg(m_maxNicknameLength).toUtf8());
        return;
    }

    QSqlQuery query(m_db);
    query.prepare("SELECT username FROM user WHERE username=:user");
    query.bindValue(":user", user);
    query.exec();
    if (query.next()) {
        sendData(socket, QString("register_reply|failed|用户名已存在").toUtf8());
        return;
    }

    QString md5Pwd = md5(pwd);
    query.prepare("INSERT INTO user (username, password, nickname) VALUES (:user, :pwd, :nick)");
    query.bindValue(":user", user);
    query.bindValue(":pwd", md5Pwd);
    query.bindValue(":nick", nick);

    if (query.exec()) {
        sendData(socket,QString("register_reply|success|注册成功").toUtf8());
        qDebug() << "用户注册成功：" << user;
    } else {
        sendData(socket, QString("register_reply|failed|%1").arg(query.lastError().text()).toUtf8());
    }
}

// 登录逻辑
// 补充：设备登录时的多设备处理（handleLogin函数优化）
void ChatServer::handleLogin(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 4) {
        sendData(socket, QString("login_reply|failed|参数错误").toUtf8());
        return;
    }
    QString user = parts[1];
    QString pwd = parts[2];
    QString devId = parts[3];

    // 输入验证
    if (!validateUsername(user)) {
        sendData(socket, QString("login_reply|failed|用户名格式错误").toUtf8());
        return;
    }
    if (!validatePassword(pwd)) {
        sendData(socket, QString("login_reply|failed|密码格式错误").toUtf8());
        return;
    }

    QString md5Pwd = md5(pwd);
    QSqlQuery query(m_db);
    query.prepare("SELECT username FROM user WHERE username=:user AND password=:pwd");
    query.bindValue(":user", user);
    query.bindValue(":pwd", md5Pwd);
    query.exec();
    if (!query.next()) {
        sendData(socket, QString("login_reply|failed|账号密码错误").toUtf8());
        return;
    }

    // 更新当前设备登录状态（DB维度）
    query.prepare("REPLACE INTO user_device (username, device_id, online_status, login_time) VALUES (:user, :dev, 1, NOW())");
    query.bindValue(":user", user);
    query.bindValue(":dev", devId);
    query.exec();

    QMutexLocker locker(&m_mutex);
    // 1) 基于在线会话数（socket）限制最大登录数，而非仅依赖device_id
    const int MAX_DEV_COUNT = 3;
    int onlineSessionCount = 0;
    QTcpSocket *oldestSocket = nullptr;
    QDateTime oldestLoginTime;
    for (auto it = m_clients.constBegin(); it != m_clients.constEnd(); ++it) {
        const DeviceInfo &devInfo = it.value();
        if (devInfo.username != user || !devInfo.online || it.key() == socket) {
            continue;
        }
        if (!it.key() || it.key()->state() != QTcpSocket::ConnectedState) {
            continue;
        }
        ++onlineSessionCount;
        if (!oldestSocket || !devInfo.loginTime.isValid() || devInfo.loginTime < oldestLoginTime) {
            oldestSocket = it.key();
            oldestLoginTime = devInfo.loginTime;
        }
    }
    if (onlineSessionCount >= MAX_DEV_COUNT && oldestSocket) {
        sendData(oldestSocket, QString("kick_out|您的账号在另一台设备登录，已被踢下线").toUtf8());
        oldestSocket->disconnectFromHost();
    }

    if (m_clients.contains(socket)) {
        m_clients.remove(socket);
    }

    // 2) 记录当前会话信息
    DeviceInfo info;
    info.username = user;
    info.deviceId = devId;
    info.online = true;
    info.socket = socket;
    info.loginTime = QDateTime::currentDateTime();
    m_clients[socket] = info;

    // 3) 获取当前真实在线会话数并广播登录通知
    QList<DeviceInfo> allDevs = getUserOnlineDevices(user);
    qDebug() << "用户" << user << "当前在线设备数：" << allDevs.size();
    if (allDevs.size() > 10) {
        qWarning() << "异常：用户" << user << "的在线设备数超过阈值，数量：" << allDevs.size();
        allDevs.clear();
        return;
    }
    for (QList<DeviceInfo>::const_iterator it = allDevs.constBegin(); it != allDevs.constEnd(); ++it) {
        DeviceInfo dev = *it;
        if (dev.socket != socket) {
            sendData(dev.socket, QString("device_login_notify|%1|%2").arg(user).arg(devId).toUtf8());
        }
    }

    sendData(socket, QString("login_reply|success|登录成功，当前在线设备数：").toUtf8() + QString::number(allDevs.size()).toUtf8());
    qDebug() << "用户登录成功：" << user << "，设备ID：" << devId;
}

// 登出逻辑
void ChatServer::handleLogout(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 2) {
        sendData(socket, QString("logout_reply|failed|参数错误").toUtf8());
        return;
    }
    QString user = parts[1];
    QString devId = parts[2];

    QSqlQuery query(m_db);
    query.prepare("UPDATE user_device SET online_status=0 WHERE username=:user AND device_id=:dev");
    query.bindValue(":user", user);
    query.bindValue(":dev", devId);
    query.exec();

    QMutexLocker locker(&m_mutex);
    DeviceInfo info = m_clients.value(socket);
    info.online = false;
    m_clients.insert(socket, info);

    sendData(socket, QString("logout_reply|success|登出成功").toUtf8());
}

// 好友申请
void ChatServer::handleFriendApply(QTcpSocket *socket, const QStringList &parts)
{
    // 1. 参数校验
    if (parts.size() < 3) {
        sendData(socket, QString("friend_apply_reply|failed|参数错误").toUtf8());
        return;
    }
    QString user1 = parts[1];  // 发送者
    QString user2 = parts[2];  // 接收者
    // 3. 校验是否已发送过未处理的好友申请
    QSqlQuery checkQuery(m_db);
    checkQuery.prepare("SELECT id FROM friend_relation WHERE user1=:user1 AND user2=:user2 AND status=0");
    checkQuery.bindValue(":user1", user1);
    checkQuery.bindValue(":user2", user2);
    // 校验查询执行失败的兜底处理
    if (!checkQuery.exec()) {
        qWarning() << "好友申请重复校验失败：" << checkQuery.lastError().text();
        sendData(socket, QString("friend_apply_reply|failed|校验申请失败：%1").arg(checkQuery.lastError().text()).toUtf8());
        return;
    }
    // 存在重复申请
    if (checkQuery.next()) {
        sendData(socket, QString("friend_apply_reply|failed|已发送过好友申请，请勿重复发送").toUtf8());
        return;
    }
    // 4. 执行好友申请插入
    QSqlQuery insertQuery(m_db);
    insertQuery.prepare("INSERT INTO friend_relation (user1, user2, status) VALUES (:user1, :user2, 0)");
    insertQuery.bindValue(":user1", user1);
    insertQuery.bindValue(":user2", user2);
    if (insertQuery.exec()) {
        // 5. 通知接收者的所有在线设备（修复range-for警告）
        QList<DeviceInfo> toDevs = getUserOnlineDevices(user2);
        // 改用const迭代器遍历，避免Qt容器detach
        for (QList<DeviceInfo>::const_iterator it = toDevs.constBegin(); it != toDevs.constEnd(); ++it) {
            const DeviceInfo &dev = *it;
            sendData(dev.socket, QString("friend_apply_notify|%1|%2").arg(user1).arg(user2).toUtf8());
        }
        // 6. 返回成功给发送者
        sendData(socket, QString("friend_apply_reply|success|申请已发送").toUtf8());
        qDebug() << "好友申请发送成功：" << user1 << "→" << user2;
    } else {
        qWarning() << "好友申请插入失败：" << insertQuery.lastError().text();
        sendData(socket, QString("friend_apply_reply|failed|%1").arg(insertQuery.lastError().text()).toUtf8());
    }
}

// 删除好友
void ChatServer::handleFriendDelete(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 3) {
        sendData(socket, QString("friend_delete_reply|failed|参数错误").toUtf8());
        return;
    }
    QString user1 = parts[1];
    QString user2 = parts[2];

    QSqlQuery query(m_db);
    query.prepare("DELETE FROM friend_relation WHERE (user1=:u1 AND user2=:u2) OR (user1=:u2 AND user2=:u1)");
    query.bindValue(":u1", user1);
    query.bindValue(":u2", user2);
    if (query.exec()) {
        sendData(socket, QString("friend_delete_reply|success|删除成功").toUtf8());
        // 通知对方
        QList<DeviceInfo> toDevs = getUserOnlineDevices(user2);
        for (DeviceInfo dev : toDevs) {
            sendData(dev.socket, QString("friend_delete_notify|%1|%2").arg(user1).arg(user2).toUtf8());
        }
    } else {
        sendData(socket, QString("friend_delete_reply|failed|%1").arg(query.lastError().text()).toUtf8());
    }
}

// 获取好友列表
void ChatServer::handleFriendList(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 2) {
        sendData(socket, QString("friend_list_reply|failed|参数错误").toUtf8());
        return;
    }
    QString user = parts[1];

    // 只查询已建立好友关系的（status=1）
    QSqlQuery query(m_db);
    query.prepare("SELECT user1, user2 FROM friend_relation WHERE (user1=:user OR user2=:user) AND status=1");
    query.bindValue(":user", user);
    query.exec();

    QStringList friends;
    while (query.next()) {
        QString u1 = query.value(0).toString();
        QString u2 = query.value(1).toString();
        // 返回对方用户名
        friends.append(u1 == user ? u2 : u1);
    }

    sendData(socket, QString("friend_list_reply|success|%1").arg(friends.join(",")).toUtf8());
}

// 获取好友申请列表
void ChatServer::handleFriendApplyList(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 2) {
        sendData(socket, QString("friend_apply_list_reply|failed|参数错误").toUtf8());
        return;
    }
    QString user = parts[1];

    // 查询发送给该用户的待处理申请
    QSqlQuery query(m_db);
    query.prepare("SELECT user1 FROM friend_relation WHERE user2=:user AND status=0");
    query.bindValue(":user", user);

    if (!query.exec()) {
        sendData(socket, QString("friend_apply_list_reply|failed|%1").arg(query.lastError().text()).toUtf8());
        return;
    }

    QStringList applicants;
    while (query.next()) {
        applicants.append(query.value(0).toString());
    }

    sendData(socket, QString("friend_apply_list_reply|success|%1").arg(applicants.join(",")).toUtf8());
}

// 同意好友申请
void ChatServer::handleFriendAccept(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 3) {
        sendData(socket, QString("friend_accept_reply|failed|参数错误").toUtf8());
        return;
    }
    QString accepter = parts[1];  // 同意者（接收者）
    QString applicant = parts[2]; // 申请者（发送者）

    // 验证输入
    if (!validateUsername(accepter) || !validateUsername(applicant)) {
        sendData(socket, QString("friend_accept_reply|failed|用户名格式错误").toUtf8());
        return;
    }

    // 更新好友关系状态为已同意
    QSqlQuery query(m_db);
    query.prepare("UPDATE friend_relation SET status=1 WHERE user1=:applicant AND user2=:accepter AND status=0");
    query.bindValue(":applicant", applicant);
    query.bindValue(":accepter", accepter);

    if (!query.exec()) {
        sendData(socket, QString("friend_accept_reply|failed|%1").arg(query.lastError().text()).toUtf8());
        return;
    }

    if (query.numRowsAffected() == 0) {
        sendData(socket, QString("friend_accept_reply|failed|未找到待处理的好友申请").toUtf8());
        return;
    }

    // 通知申请者
    QList<DeviceInfo> applicantDevs = getUserOnlineDevices(applicant);
    for (QList<DeviceInfo>::const_iterator it = applicantDevs.constBegin(); it != applicantDevs.constEnd(); ++it) {
        const DeviceInfo &dev = *it;
        sendData(dev.socket, QString("friend_accept_notify|%1|%2").arg(accepter).arg(applicant).toUtf8());
    }

    sendData(socket, QString("friend_accept_reply|success|已同意好友申请").toUtf8());
    qDebug() << "好友申请已同意：" << applicant << "→" << accepter;
}

// 拒绝好友申请
void ChatServer::handleFriendReject(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 3) {
        sendData(socket, QString("friend_reject_reply|failed|参数错误").toUtf8());
        return;
    }
    QString rejecter = parts[1];  // 拒绝者
    QString applicant = parts[2]; // 申请者

    // 验证输入
    if (!validateUsername(rejecter) || !validateUsername(applicant)) {
        sendData(socket, QString("friend_reject_reply|failed|用户名格式错误").toUtf8());
        return;
    }

    // 删除好友申请记录
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM friend_relation WHERE user1=:applicant AND user2=:rejecter AND status=0");
    query.bindValue(":applicant", applicant);
    query.bindValue(":rejecter", rejecter);

    if (!query.exec()) {
        sendData(socket, QString("friend_reject_reply|failed|%1").arg(query.lastError().text()).toUtf8());
        return;
    }

    if (query.numRowsAffected() == 0) {
        sendData(socket, QString("friend_reject_reply|failed|未找到待处理的好友申请").toUtf8());
        return;
    }

    // 通知申请者
    QList<DeviceInfo> applicantDevs = getUserOnlineDevices(applicant);
    for (QList<DeviceInfo>::const_iterator it = applicantDevs.constBegin(); it != applicantDevs.constEnd(); ++it) {
        const DeviceInfo &dev = *it;
        sendData(dev.socket, QString("friend_reject_notify|%1|%2").arg(rejecter).arg(applicant).toUtf8());
    }

    sendData(socket, QString("friend_reject_reply|success|已拒绝好友申请").toUtf8());
    qDebug() << "好友申请已拒绝：" << applicant << "→" << rejecter;
}

// 私聊文本消息：发送到所有在线设备（handleTextMsg函数修改）
void ChatServer::handleTextMsg(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 5) {
        sendData(socket, QString("msg_reply|failed|参数错误").toUtf8());
        return;
    }
    QString from = parts[1];
    QString to = parts[2];
    QString content = parts[3];
    QString msgType = parts[4];
    const bool hasQuote = (parts.size() >= 8 && !parts[5].isEmpty());
    QString refMsgId;
    QString refSenderB64;
    QString refPreviewB64;
    if (hasQuote) {
        refMsgId = parts[5];
        refSenderB64 = parts[6];
        refPreviewB64 = parts[7];
    }

    // 输入验证
    if (!validateUsername(from) || !validateUsername(to)) {
        sendData(socket, QString("msg_reply|failed|用户名格式错误").toUtf8());
        return;
    }
    if (!validateMessageContent(content)) {
        sendData(socket, QString("msg_reply|failed|消息内容格式错误（长度1-%1）").arg(m_maxMessageLength).toUtf8());
        return;
    }

    // 检查对方是否在线（仅私聊）
    if (msgType == "private") {
        QList<DeviceInfo> toDevs = getUserOnlineDevices(to);
        if (toDevs.isEmpty()) {
            sendData(socket, QString("msg_reply|failed|对方不在线，无法发送消息").toUtf8());
            return;
        }
    }

    QString msgId = genUUID();
    QSqlQuery query(m_db);
    if (msgType == "private") {
        query.prepare("INSERT INTO chat_msg (msg_id, msg_type, msg_subtype, sender, receiver, content, send_time, expire_time) VALUES (:id, 'private', 'text', :from, :to, :content, NOW(), DATE_ADD(NOW(), INTERVAL 10 MINUTE))");
        query.bindValue(":to", to);
    }
    query.bindValue(":id", msgId);
    query.bindValue(":from", from);
    query.bindValue(":content", content);
    query.exec();

    if (msgType == "private") {
        // 关键：获取接收者的所有在线设备，逐个发送
        QList<DeviceInfo> toDevs = getUserOnlineDevices(to);
        for (DeviceInfo dev : toDevs) {
            QString packet = QString("text_msg|%1|%2|%3|%4").arg(msgId).arg(from).arg(to).arg(content);
            if (hasQuote) {
                packet += QString("|%1|%2|%3").arg(refMsgId).arg(refSenderB64).arg(refPreviewB64);
            }
            sendData(dev.socket, packet.toUtf8());
        }
    }
    sendData(socket, QString("msg_reply|success|%1|发送成功").arg(msgId).toUtf8());
}

// 图片请求
void ChatServer::handleImgReq(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 7) {
        sendData(socket, QString("img_reply|failed|参数错误").toUtf8());
        return;
    }
    QString from = parts[1];
    QString to = parts[2];
    QString groupId = parts[3];
    QString fileName = parts[4];
    qint64 fileSize = parts[5].toLongLong();
    QString msgId = parts[6];

    // 输入验证
    if (!validateUsername(from)) {
        sendData(socket, QString("img_reply|failed|%1|发送者格式错误").arg(msgId).toUtf8());
        return;
    }
    if (!to.isEmpty() && !validateUsername(to)) {
        sendData(socket, QString("img_reply|failed|%1|接收者格式错误").arg(msgId).toUtf8());
        return;
    }

    if (fileSize > m_imgMaxSize) {
        sendData(socket, QString("img_reply|failed|%1|图片超过%2MB").arg(msgId).arg(m_imgMaxSize / 1024 / 1024).toUtf8());
        return;
    }

    int totalSlice = (fileSize + m_imgSliceSize - 1) / m_imgSliceSize;
    ImgTransferCtx ctx;
    ctx.msgId = msgId;
    ctx.sender = from;
    ctx.receiver = to;
    ctx.groupId = groupId;
    ctx.fileName = fileName;
    ctx.fileSize = fileSize;
    ctx.totalSlice = totalSlice;
    ctx.receivedSlice = 0;
    ctx.savePath = QString("%1%2_%3").arg(m_imgDir).arg(msgId).arg(fileName);
    ctx.createTime = QDateTime::currentDateTime();

    m_imgCtxMap.insert(msgId, ctx);
    sendData(socket, QString("img_reply|success|%1|%2").arg(msgId).arg(totalSlice).toUtf8());
}

// 图片拉取请求（接收端从服务端下载文件）
void ChatServer::handleImgFetch(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 4) {
        sendData(socket, QString("img_data_begin|failed|||0|参数错误").toUtf8());
        return;
    }

    const QString msgId = parts[1];
    const QString reqUser = parts[2];
    const QString serverPath = parts[3];

    QFileInfo fileInfo(serverPath);
    if (!fileInfo.exists() || !fileInfo.isFile()) {
        sendData(socket, QString("img_data_begin|failed|%1||0|文件不存在").arg(msgId).toUtf8());
        return;
    }

    if (!validateUsername(reqUser)) {
        sendData(socket, QString("img_data_begin|failed|%1||0|请求用户格式错误").arg(msgId).toUtf8());
        return;
    }

    QFile file(fileInfo.absoluteFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        sendData(socket, QString("img_data_begin|failed|%1||0|无法读取图片").arg(msgId).toUtf8());
        return;
    }

    const int fetchSliceSize = 4096;
    const qint64 fileSize = file.size();
    const int totalSlice = static_cast<int>((fileSize + fetchSliceSize - 1) / fetchSliceSize);
    const QString fileName = fileInfo.fileName();

    sendData(socket, QString("img_data_begin|success|%1|%2|%3|%4")
             .arg(msgId)
             .arg(fileName)
             .arg(fileSize)
             .arg(totalSlice).toUtf8());

    for (int i = 0; i < totalSlice; ++i) {
        QByteArray chunk = file.read(fetchSliceSize);
        QByteArray packet = QString("img_data_slice|%1|%2\n").arg(msgId).arg(i).toUtf8();
        packet.append(chunk);
        sendData(socket, packet);
    }

    sendData(socket, QString("img_data_end|%1").arg(msgId).toUtf8());
}

// 图片分片
void ChatServer::handleImgSlice(QTcpSocket *socket, const QStringList &parts, const QByteArray &sliceData)
{
    if (parts.size() < 3) return;
    QString msgId = parts[1];
    int sliceIdx = parts[2].toInt();

    if (!m_imgCtxMap.contains(msgId)) return;
    ImgTransferCtx &ctx = m_imgCtxMap[msgId];

    ctx.sliceMap.insert(sliceIdx, sliceData);
    ctx.receivedSlice++;

    if (ctx.receivedSlice == ctx.totalSlice) {
        if (mergeImgSlice(msgId)) {
            QSqlQuery query(m_db);
            if (ctx.groupId.isEmpty()) {
                query.prepare("INSERT INTO chat_msg (msg_id, msg_type, msg_subtype, sender, receiver, file_path, file_size, send_time, expire_time) VALUES (:id, 'private', 'img', :from, :to, :path, :size, NOW(), DATE_ADD(NOW(), INTERVAL 10 MINUTE))");
                query.bindValue(":to", ctx.receiver);
            } else {
                query.prepare("INSERT INTO chat_msg (msg_id, msg_type, msg_subtype, sender, group_id, file_path, file_size, send_time, expire_time) VALUES (:id, 'group', 'img', :from, :group, :path, :size, NOW(), DATE_ADD(NOW(), INTERVAL 10 MINUTE))");
                query.bindValue(":group", ctx.groupId);
            }
            query.bindValue(":id", msgId);
            query.bindValue(":from", ctx.sender);
            query.bindValue(":path", ctx.savePath);
            query.bindValue(":size", ctx.fileSize);
            query.exec();

            // 关键：广播到接收者所有在线设备
            QString notify;
            if (ctx.groupId.isEmpty()) {
                notify = QString("img_msg|%1|%2|%3|%4").arg(msgId).arg(ctx.sender).arg(ctx.receiver).arg(ctx.savePath);
                QList<DeviceInfo> toDevs = getUserOnlineDevices(ctx.receiver);
                for (DeviceInfo dev : toDevs) sendData(dev.socket, notify.toUtf8());
            } else {
                notify = QString("group_img|%1|%2|%3|%4").arg(msgId).arg(ctx.groupId).arg(ctx.sender).arg(ctx.savePath);
                QSqlQuery q(m_db);
                q.prepare("SELECT username FROM group_member WHERE group_id=:group");
                q.bindValue(":group", ctx.groupId);
                q.exec();
                while (q.next()) {
                    QString member = q.value(0).toString();
                    QList<DeviceInfo> devs = getUserOnlineDevices(member);
                    for (DeviceInfo dev : devs) sendData(dev.socket, notify.toUtf8());
                }
            }
            sendData(socket, QString("img_slice_reply|success|%1").arg(msgId).toUtf8());
        } else {
            sendData(socket, QString("img_slice_reply|failed|%1|合并失败").arg(msgId).toUtf8());
        }
        m_imgCtxMap.remove(msgId);
    }
}

// 消息撤回
void ChatServer::handleMsgRecall(QTcpSocket *socket, const QStringList &parts)
{
    // 新协议：msg_recall|requestId|msgId|sender|chatType|targetId|preview
    if (parts.size() < 6) {
        sendData(socket, QString("msg_recall_reply||failed||invalid_request").toUtf8());
        return;
    }

    QString requestId = parts[1];
    QString msgId = parts[2];
    QString sender = parts[3];
    QString chatType = parts[4]; // private/group
    QString targetId = parts[5];
    Q_UNUSED(targetId);

    // 基础校验
    if (requestId.isEmpty() || msgId.isEmpty() || sender.isEmpty()) {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|invalid_request").arg(requestId, msgId).toUtf8());
        return;
    }

    // 校验是否在撤回时限内
    if (!isMsgCanRecall(msgId)) {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|timeout").arg(requestId, msgId).toUtf8());
        return;
    }

    QSqlQuery query(m_db);
    // 是否存在且消息类型匹配
    query.prepare("SELECT sender, msg_type, status, receiver, group_id FROM chat_msg WHERE msg_id=:id");
    query.bindValue(":id", msgId);
    if (!query.exec() || !query.next()) {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|not_found").arg(requestId, msgId).toUtf8());
        return;
    }
    const QString dbSender = query.value(0).toString();
    const QString dbMsgType = query.value(1).toString();
    const QString dbStatus = query.value(2).toString();
    const QString dbReceiver = query.value(3).toString();
    const QString dbGroupId = query.value(4).toString();

    if (dbStatus == "recall") {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|already_recalled").arg(requestId, msgId).toUtf8());
        return;
    }
    if (dbMsgType != chatType) {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|invalid_chat").arg(requestId, msgId).toUtf8());
        return;
    }
    if (dbSender != sender) {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|forbidden").arg(requestId, msgId).toUtf8());
        return;
    }

    if (chatType == "private") {
        query.prepare("UPDATE chat_msg SET status='recall' WHERE msg_id=:id AND sender=:sender AND msg_type='private' AND status<>'recall'");
    } else if (chatType == "group") {
        query.prepare("UPDATE chat_msg SET status='recall' WHERE msg_id=:id AND sender=:sender AND msg_type='group' AND status<>'recall'");
    } else {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|invalid_chat").arg(requestId, msgId).toUtf8());
        return;
    }

    query.bindValue(":id", msgId);
    query.bindValue(":sender", sender);

    if (query.exec() && query.numRowsAffected() > 0) {
        const QString notifyReason = "ok";
        // 通知发送者其他设备（多端同步）
        QList<DeviceInfo> senderDevices = getUserOnlineDevices(sender);
        for (const DeviceInfo &dev : senderDevices) {
            if (dev.socket == socket) {
                continue;
            }
            sendData(dev.socket,
                     QString("msg_recall_notify|%1|%2|%3|%4||%5")
                         .arg(requestId, msgId, sender, chatType, notifyReason)
                         .toUtf8());
        }

        if (chatType == "private") {
            QList<DeviceInfo> toDevs = getUserOnlineDevices(dbReceiver);
            for (const DeviceInfo &dev : toDevs) {
                sendData(dev.socket,
                         QString("msg_recall_notify|%1|%2|%3|private||%4")
                             .arg(requestId, msgId, sender, notifyReason)
                             .toUtf8());
            }
        } else {
            QSqlQuery q(m_db);
            q.prepare("SELECT username FROM group_member WHERE group_id=:group");
            q.bindValue(":group", dbGroupId);
            q.exec();
            while (q.next()) {
                QString member = q.value(0).toString();
                QList<DeviceInfo> devs = getUserOnlineDevices(member);
                for (const DeviceInfo &dev : devs) {
                    sendData(dev.socket,
                             QString("msg_recall_notify|%1|%2|%3|group|%4|%5")
                                 .arg(requestId, msgId, sender, dbGroupId, notifyReason)
                                 .toUtf8());
                }
            }
        }
        sendData(socket, QString("msg_recall_reply|%1|success|%2|ok").arg(requestId, msgId).toUtf8());
    } else {
        sendData(socket, QString("msg_recall_reply|%1|failed|%2|not_found").arg(requestId, msgId).toUtf8());
    }
}

// 历史消息查询
void ChatServer::handleHistoryMsg(QTcpSocket *socket, const QStringList &parts)
{
    // 格式: history_msg|username|chatType|target|page|pageSize
    // chatType: private/group
    // target: 对方用户名或群ID
    if (parts.size() < 6) {
        sendData(socket, QString("history_msg_reply|failed|参数错误（格式：history_msg|username|chatType|target|page|pageSize）").toUtf8());
        return;
    }

    QString username = parts[1];
    QString chatType = parts[2];
    QString target = parts[3];
    int page = parts[4].toInt();
    int pageSize = parts[5].toInt();

    // 验证输入
    if (!validateUsername(username)) {
        sendData(socket, QString("history_msg_reply|failed|用户名格式错误").toUtf8());
        return;
    }
    if (page < 1) page = 1;
    if (pageSize < 1 || pageSize > 100) pageSize = 20; // 限制最大每页100条

    int offset = (page - 1) * pageSize;

    QSqlQuery query(m_db);
    QString sql;

    if (chatType == "private") {
        // 查询私聊历史消息
        sql = "SELECT msg_id, sender, receiver, content, file_path, msg_subtype, status, send_time "
              "FROM chat_msg WHERE msg_type='private' "
              "AND ((sender=:user1 AND receiver=:user2) OR (sender=:user2 AND receiver=:user1)) "
              "ORDER BY send_time DESC LIMIT :limit OFFSET :offset";
        query.prepare(sql);
        query.bindValue(":user1", username);
        query.bindValue(":user2", target);
    } else if (chatType == "group") {
        // 查询群聊历史消息
        sql = "SELECT msg_id, sender, group_id, content, file_path, msg_subtype, status, send_time "
              "FROM chat_msg WHERE msg_type='group' AND group_id=:groupId "
              "ORDER BY send_time DESC LIMIT :limit OFFSET :offset";
        query.prepare(sql);
        query.bindValue(":groupId", target);
    } else {
        sendData(socket, QString("history_msg_reply|failed|不支持的消息类型").toUtf8());
        return;
    }

    query.bindValue(":limit", pageSize);
    query.bindValue(":offset", offset);

    if (!query.exec()) {
        sendData(socket, QString("history_msg_reply|failed|%1").arg(query.lastError().text()).toUtf8());
        return;
    }

    // 构建消息列表
    QStringList msgList;
    while (query.next()) {
        QString msgId = query.value(0).toString();
        QString sender = query.value(1).toString();
        QString content = query.value(3).toString();
        QString filePath = query.value(4).toString();
        QString msgSubtype = query.value(5).toString();
        QString status = query.value(6).toString();
        QString sendTime = query.value(7).toDateTime().toString("yyyy-MM-dd hh:mm:ss");

        // 转义特殊字符
        content.replace("|", "\\|");
        filePath.replace("|", "\\|");

        QString msgData;
        if (chatType == "private") {
            msgData = QString("%1|%2|%3|%4|%5|%6|%7").arg(msgId).arg(sender).arg(msgSubtype).arg(content).arg(filePath).arg(status).arg(sendTime);
        } else {
            msgData = QString("%1|%2|%3|%4|%5|%6|%7").arg(msgId).arg(sender).arg(msgSubtype).arg(content).arg(filePath).arg(status).arg(sendTime);
        }
        msgList.append(msgData);
    }

    // 查询总消息数
    QSqlQuery countQuery(m_db);
    int totalCount = 0;
    if (chatType == "private") {
        countQuery.prepare("SELECT COUNT(*) FROM chat_msg WHERE msg_type='private' "
                          "AND ((sender=:user1 AND receiver=:user2) OR (sender=:user2 AND receiver=:user1))");
        countQuery.bindValue(":user1", username);
        countQuery.bindValue(":user2", target);
    } else {
        countQuery.prepare("SELECT COUNT(*) FROM chat_msg WHERE msg_type='group' AND group_id=:groupId");
        countQuery.bindValue(":groupId", target);
    }
    if (countQuery.exec() && countQuery.next()) {
        totalCount = countQuery.value(0).toInt();
    }

    int totalPages = (totalCount + pageSize - 1) / pageSize;

    // 发送响应
    QString response = QString("history_msg_reply|success|%1|%2|%3|%4")
                       .arg(page).arg(totalPages).arg(totalCount).arg(msgList.join(";"));
    sendData(socket, response.toUtf8());

    qDebug() << "历史消息查询成功：" << username << "，类型：" << chatType << "，页码：" << page << "，数量：" << msgList.size();
}

// 创建群聊
void ChatServer::handleGroupCreate(QTcpSocket *socket, const QStringList &parts)
{
    // 1. 协议参数校验（指令格式：group_create|创建者|群名）
    if (parts.size() < 3) {
        sendData(socket,QString( "group_create_reply|failed|参数错误：需传递【创建者|群名】").toUtf8());
        qWarning() << "创建群聊参数错误：parts长度=" << parts.size() << "，数据=" << parts.join("|");
        return;
    }

    // 2. 解析并校验核心参数
    QString creator = parts[1].trimmed();    // 创建者用户名
    QString groupName = parts[2].trimmed();  // 群名称
    if (creator.isEmpty()) {
        sendData(socket, QString("group_create_reply|failed|创建者用户名不能为空").toUtf8());
        return;
    }
    if (groupName.isEmpty()) {
        sendData(socket, QString("group_create_reply|failed|群名称不能为空").toUtf8());
        return;
    }

    // 3. 加锁保证线程安全（关键：防止多客户端并发操作数据库）
    //QMutexLocker locker(&m_mutex);
    // 4. 生成唯一群ID
    QString groupId = genUUID();
    if (groupId.isEmpty()) {
        sendData(socket, QString("group_create_reply|failed|生成群ID失败").toUtf8());
        qCritical() << "生成群UUID失败";
        return;
    }

    // 5. 插入群基础信息（统一表名为`chat_group`，若数据库表名是`group`需修改）
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO chat_group (group_id, group_name, creator, create_time) VALUES (:id, :name, :creator, NOW())");
    query.bindValue(":id", groupId);
    query.bindValue(":name", groupName);
    query.bindValue(":creator", creator);

    if (!query.exec()) {
        QString errMsg = query.lastError().text();
        sendData(socket, QString("group_create_reply|failed|创建群聊失败：%1").arg(errMsg).toUtf8());
        qCritical() << "插入群基础信息失败：" << errMsg << "，创建者=" << creator << "，群名=" << groupName;
        return;
    }

    // 6. 插入创建者为群主（group_member表，新增填充group_name）
    query.prepare("INSERT INTO group_member (group_id, group_name, username, role, join_time) VALUES (:group, :groupName, :user, 'owner', NOW())");
    query.bindValue(":group", groupId);
    query.bindValue(":groupName", groupName); // 新增：填充群名
    query.bindValue(":user", creator);

    if (!query.exec()) {
        QString errMsg = query.lastError().text();
        // 回滚群基础信息插入（避免脏数据）
        query.exec(QString("DELETE FROM chat_group WHERE group_id='%1'").arg(groupId));
        sendData(socket, QString("group_create_reply|failed|添加群主失败：%1").arg(errMsg).toUtf8());
        qCritical() << "插入群成员失败：" << errMsg << "，群ID=" << groupId;
        return;
    }
    // 7. 发送创建成功响应（返回群ID，客户端需保存）
    sendData(socket, QString("group_create_reply|success|%1|%2").arg(groupId).arg(groupName).toUtf8());
    qInfo() << "群聊创建成功：群ID=" << groupId << "，群名=" << groupName << "，创建者=" << creator;
}

// 添加群成员（完整修复版）
void ChatServer::handleGroupAddMember(QTcpSocket *socket, const QStringList &parts)
{
    // 1. 修正参数校验：需至少5个部分（cmd|groupId|operatorUser|member|groupName）
    if (parts.size() < 5) {
        sendData(socket, QString("group_add_reply|failed|参数错误").toUtf8());
        return;
    }

    QString groupId = parts[1];       // 群ID
    QString operatorUser = parts[2]; // 操作者（加人者）
    QString member = parts[3];       // 被添加的成员
    QString groupName = parts[4];    // 群名称（修复未定义变量问题）

    // 2. 加锁保证线程安全（数据库+客户端列表操作）
    //QMutexLocker locker(&m_mutex);

    // 3. 校验操作者权限（补充exec失败兜底）
    QSqlQuery authQuery(m_db);
    authQuery.prepare("SELECT role FROM group_member WHERE group_id=:group AND username=:user");
    authQuery.bindValue(":group", groupId);
    authQuery.bindValue(":user", operatorUser);

    // 权限查询执行失败的兜底处理
    if (!authQuery.exec()) {
        qWarning() << "群权限校验失败：" << authQuery.lastError().text();
        sendData(socket, QString("group_add_reply|failed|权限校验失败：%1").arg(authQuery.lastError().text()).toUtf8());
        return;
    }

    // 无群成员记录 或 非群主/管理员
    if (!authQuery.next() || (authQuery.value(0).toString() != "owner" && authQuery.value(0).toString() != "admin")) {
        sendData(socket, QString("group_add_reply|failed|无权限添加成员").toUtf8());
        return;
    }

    // 4. 校验被添加人是否已在群中（避免重复添加）
    QSqlQuery checkQuery(m_db);
    checkQuery.prepare("SELECT 1 FROM group_member WHERE group_id=:group AND username=:user");
    checkQuery.bindValue(":group", groupId);
    checkQuery.bindValue(":user", member);
    if (checkQuery.exec() && checkQuery.next()) {
        sendData(socket, QString("group_add_reply|failed|该用户已在群中，无需重复添加").toUtf8());
        return;
    }

    // 5. 执行添加操作（新增填充group_name）
    QSqlQuery insertQuery(m_db);
    insertQuery.prepare("INSERT INTO group_member (group_id, group_name, username, role, join_time) VALUES (:group, :groupName, :user, 'member', NOW())");
    insertQuery.bindValue(":group", groupId);
    insertQuery.bindValue(":groupName", groupName); // 新增：填充群名
    insertQuery.bindValue(":user", member);

    if (insertQuery.exec()) {
        // 添加成功：返回结果给操作者
        sendData(socket, QString("group_add_reply|success|添加成功").toUtf8());
        qDebug() << "群成员添加成功：群ID" << groupId << "群名称"<<groupName<<"，添加用户" << member;

        // 6. 通知被添加的成员（修复容器遍历警告）
        QList<DeviceInfo> devs = getUserOnlineDevices(member);
        // 改用const迭代器遍历，避免Qt容器detach
        QString safeGroupName = groupName.isEmpty() ? "未命名群聊" : groupName; // 兜底群名
        for (QList<DeviceInfo>::const_iterator it = devs.constBegin(); it != devs.constEnd(); ++it) {
            const DeviceInfo &dev = *it;
            sendData(dev.socket, QString("group_add_notify|%1|%2|%3").arg(groupId).arg(safeGroupName).arg(operatorUser).toUtf8());
        }
    } else {
        // 添加失败：返回具体错误（补充服务端日志）
        LOG_WARNING(QString("群成员添加失败：%1，群ID：%2，用户：%3")
                    .arg(insertQuery.lastError().text()).arg(groupId).arg(member));
        sendData(socket, QString("group_add_reply|failed|%1").arg(insertQuery.lastError().text()).toUtf8());
    }
}

// 删除群成员
void ChatServer::handleGroupRemoveMember(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 4) {
        sendData(socket, QString("group_remove_reply|failed|参数错误（格式：group_remove|groupId|operatorUser|member）").toUtf8());
        return;
    }

    QString groupId = parts[1];
    QString operatorUser = parts[2];
    QString member = parts[3];

    // 验证输入
    if (!validateUsername(operatorUser) || !validateUsername(member)) {
        sendData(socket, QString("group_remove_reply|failed|用户名格式错误").toUtf8());
        return;
    }

    // 获取操作者角色
    QString operatorRole = getUserGroupRole(operatorUser, groupId);
    QString memberRole = getUserGroupRole(member, groupId);

    // 权限检查：只有群主可以删除任何人，管理员只能删除普通成员
    if (operatorRole != "owner") {
        if (operatorRole != "admin" || memberRole == "owner" || memberRole == "admin") {
            sendData(socket, QString("group_remove_reply|failed|无权限删除该成员").toUtf8());
            return;
        }
    }

    // 不能删除自己
    if (operatorUser == member) {
        sendData(socket, QString("group_remove_reply|failed|不能删除自己，请使用退出群聊功能").toUtf8());
        return;
    }

    // 执行删除
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM group_member WHERE group_id=:group AND username=:user");
    query.bindValue(":group", groupId);
    query.bindValue(":user", member);

    if (!query.exec()) {
        sendData(socket, QString("group_remove_reply|failed|%1").arg(query.lastError().text()).toUtf8());
        return;
    }

    if (query.numRowsAffected() == 0) {
        sendData(socket, QString("group_remove_reply|failed|该用户不在群中").toUtf8());
        return;
    }

    // 通知被删除的成员
    QList<DeviceInfo> memberDevs = getUserOnlineDevices(member);
    for (QList<DeviceInfo>::const_iterator it = memberDevs.constBegin(); it != memberDevs.constEnd(); ++it) {
        const DeviceInfo &dev = *it;
        sendData(dev.socket, QString("group_remove_notify|%1|%2|%3").arg(groupId).arg(member).arg(operatorUser).toUtf8());
    }

    sendData(socket, QString("group_remove_reply|success|删除成功").toUtf8());
    LOG_INFO(QString("群成员已删除：群ID=%1，操作者=%2，被删除成员=%3").arg(groupId).arg(operatorUser).arg(member));
}

// 退出群聊
void ChatServer::handleGroupQuit(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 3) {
        sendData(socket, QString("group_quit_reply|failed|参数错误（格式：group_quit|groupId|username）").toUtf8());
        return;
    }

    QString groupId = parts[1];
    QString username = parts[2];

    // 验证输入
    if (!validateUsername(username)) {
        sendData(socket, QString("group_quit_reply|failed|用户名格式错误").toUtf8());
        return;
    }

    // 检查是否是群主
    QString role = getUserGroupRole(username, groupId);
    if (role == "owner") {
        sendData(socket, QString("group_quit_reply|failed|群主不能退出群聊，请先转让群主或解散群聊").toUtf8());
        return;
    }

    // 执行退出
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM group_member WHERE group_id=:group AND username=:user");
    query.bindValue(":group", groupId);
    query.bindValue(":user", username);

    if (!query.exec()) {
        sendData(socket, QString("group_quit_reply|failed|%1").arg(query.lastError().text()).toUtf8());
        return;
    }

    if (query.numRowsAffected() == 0) {
        sendData(socket, QString("group_quit_reply|failed|您不在该群中").toUtf8());
        return;
    }

    sendData(socket, QString("group_quit_reply|success|退出成功").toUtf8());
    LOG_INFO(QString("用户退出群聊：群ID=%1，用户名=%2").arg(groupId).arg(username));
}

// 解散群聊
void ChatServer::handleGroupDismiss(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 3) {
        sendData(socket, QString("group_dismiss_reply|failed|参数错误（格式：group_dismiss|groupId|username）").toUtf8());
        return;
    }

    QString groupId = parts[1];
    QString username = parts[2];

    // 验证输入
    if (!validateUsername(username)) {
        sendData(socket, QString("group_dismiss_reply|failed|用户名格式错误").toUtf8());
        return;
    }

    // 只有群主可以解散群聊
    QString role = getUserGroupRole(username, groupId);
    if (role != "owner") {
        sendData(socket, QString("group_dismiss_reply|failed|只有群主可以解散群聊").toUtf8());
        return;
    }

    // 获取群成员列表（用于通知）
    QSqlQuery memberQuery(m_db);
    memberQuery.prepare("SELECT username FROM group_member WHERE group_id=:group");
    memberQuery.bindValue(":group", groupId);
    memberQuery.exec();

    QStringList members;
    while (memberQuery.next()) {
        members.append(memberQuery.value(0).toString());
    }

    // 删除群成员
    QSqlQuery deleteMembers(m_db);
    deleteMembers.prepare("DELETE FROM group_member WHERE group_id=:group");
    deleteMembers.bindValue(":group", groupId);
    if (!deleteMembers.exec()) {
        sendData(socket, QString("group_dismiss_reply|failed|删除群成员失败：%1").arg(deleteMembers.lastError().text()).toUtf8());
        return;
    }

    // 删除群
    QSqlQuery deleteGroup(m_db);
    deleteGroup.prepare("DELETE FROM chat_group WHERE group_id=:group");
    deleteGroup.bindValue(":group", groupId);
    if (!deleteGroup.exec()) {
        sendData(socket, QString("group_dismiss_reply|failed|删除群失败：%1").arg(deleteGroup.lastError().text()).toUtf8());
        return;
    }

    // 通知所有群成员
    for (const QString &member : members) {
        QList<DeviceInfo> devs = getUserOnlineDevices(member);
        for (QList<DeviceInfo>::const_iterator it = devs.constBegin(); it != devs.constEnd(); ++it) {
            const DeviceInfo &dev = *it;
            sendData(dev.socket, QString("group_dismiss_notify|%1|%2").arg(groupId).arg(username).toUtf8());
        }
    }

    sendData(socket, QString("group_dismiss_reply|success|群聊已解散").toUtf8());
    LOG_INFO(QString("群聊已解散：群ID=%1，操作者=%2").arg(groupId).arg(username));
}

// 获取群成员列表
void ChatServer::handleGroupMemberList(QTcpSocket *socket, const QStringList &parts)
{
    if (parts.size() < 2) {
        sendData(socket, QString("group_members_reply|failed|参数错误（格式：group_members|groupId）").toUtf8());
        return;
    }

    QString groupId = parts[1];

    QSqlQuery query(m_db);
    query.prepare("SELECT username, role FROM group_member WHERE group_id=:group ORDER BY role, username");
    query.bindValue(":group", groupId);

    if (!query.exec()) {
        sendData(socket, QString("group_members_reply|failed|%1").arg(query.lastError().text()).toUtf8());
        return;
    }

    QStringList members;
    while (query.next()) {
        QString username = query.value(0).toString();
        QString role = query.value(1).toString();
        members.append(QString("%1|%2").arg(username).arg(role));
    }

    sendData(socket, QString("group_members_reply|success|%1").arg(members.join(",")).toUtf8());
}

// 获取用户在群中的角色
QString ChatServer::getUserGroupRole(const QString &username, const QString &groupId)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT role FROM group_member WHERE group_id=:group AND username=:user");
    query.bindValue(":group", groupId);
    query.bindValue(":user", username);
    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    return "";
}

// 处理群消息（核心函数）
void ChatServer::handleGroupMsg(QTcpSocket *socket, const QStringList &parts)
{
    // 1. 协议参数校验（匹配客户端5段式指令）
    if (parts.size() < 5 ) {
        sendData(socket, QString("group_msg_reply|failed|参数错误：群消息协议格式不匹配").toUtf8());
        qWarning() << "群消息参数错误：parts长度=" << parts.size() << "，消息类型=" << (parts.size()>=5 ? parts[4] : "空");
        return;
    }

    // 2. 解析参数（与客户端协议严格对齐）
    QString sender = parts[1];       // 发送者用户名
    QString groupId = parts[2];      // 目标群ID
    QString msgContent = parts[3];   // 消息内容
    QString msgType = parts[4];      //群消息
    const bool hasQuote = (parts.size() >= 8 && !parts[5].isEmpty());
    QString refMsgId;
    QString refSenderB64;
    QString refPreviewB64;
    if (hasQuote) {
        refMsgId = parts[5];
        refSenderB64 = parts[6];
        refPreviewB64 = parts[7];
    }
    // 消息内容空值校验
    if (sender.isEmpty() || groupId.isEmpty() || msgContent.isEmpty()) {
        sendData(socket, QString("group_msg_reply|failed|参数错误：发送者/群ID/消息内容不能为空").toUtf8());
        return;
    }

    // 3. 加锁保证线程安全（数据库操作+客户端列表遍历）
    //QMutexLocker locker(&m_mutex);

    // 4. 校验发送者是否为该群成员（禁止非群成员发消息）
    if (!isUserInGroup(sender, groupId)) {
        sendData(socket, QString("group_msg_reply|failed|你不是群<%1>的成员，无法发送消息").arg(groupId).toUtf8());
        qWarning() << "非群成员发消息：用户" << sender << "，群ID" << groupId;
        return;
    }

    // 5. 查询群内所有在线成员
    QSqlQuery selectQuery(m_db);
    selectQuery.prepare("SELECT username FROM group_member WHERE group_id=:group");
    selectQuery.bindValue(":group", groupId);
    if (!selectQuery.exec()) {
        QString errMsg = selectQuery.lastError().text();
        sendData(socket, QString("group_msg_reply|failed|查询群成员失败：%1").arg(errMsg).toUtf8());
        qCritical() << "查询群成员失败：" << errMsg << "，群ID" << groupId;
        return;
    }
    QString msgId = genUUID();
    if (msgType == "group") {
        QSqlQuery insertQuery(m_db);
        insertQuery.prepare("INSERT INTO chat_msg (msg_id, msg_type, msg_subtype, sender, group_id, content, send_time, expire_time) VALUES (:id, 'group', 'text', :from, :group, :content, NOW(), DATE_ADD(NOW(), INTERVAL 10 MINUTE))");
        insertQuery.bindValue(":group", groupId);
        insertQuery.bindValue(":id", msgId);
        insertQuery.bindValue(":from", sender);
        insertQuery.bindValue(":content", msgContent);
        insertQuery.exec();
    }

    // 6. 获取群名（转发消息时携带，客户端显示用）
    QString groupName = getGroupNameById(groupId);
    // 群名兜底（避免空值）
    if (groupName.isEmpty()) {
        groupName = QString("群<%1>").arg(groupId);
    }

    // 7. 遍历群成员，转发消息给所有在线成员
    int forwardCount = 0; // 统计成功转发的设备数
    if(msgType=="group"){
        while (selectQuery.next()) {
            QString member = selectQuery.value(0).toString();
            QList<DeviceInfo> devs = getUserOnlineDevices(member);
            for (QList<DeviceInfo>::const_iterator it = devs.constBegin(); it != devs.constEnd(); ++it) {
                const DeviceInfo &dev = *it;
                // 校验设备socket有效性
                if (dev.socket && dev.socket->state() == QTcpSocket::ConnectedState) {
                    // 构造转发指令：group_msg_notify|群ID|群名|信息ID|发送者|消息内容
                    QString notifyCmd = QString("group_msg_notify|%1|%2|%3|%4|%5")
                                            .arg(groupId)
                                            .arg(groupName)
                                            .arg(msgId)
                                            .arg(sender)
                                            .arg(msgContent);
                    if (hasQuote) {
                        notifyCmd += QString("|%1|%2|%3").arg(refMsgId).arg(refSenderB64).arg(refPreviewB64);
                    }
                    sendData(dev.socket, notifyCmd.toUtf8());
                    forwardCount++;
                }
            }
        }
    }

    // 8. 向发送者返回成功结果
    QString replyMsg = QString("group_msg_reply|success|消息已发送，成功转发给%1个在线设备").arg(forwardCount);
    sendData(socket, replyMsg.toUtf8());
    qInfo() << "群消息发送成功：发送者" << sender << "，群ID" << groupId << "，转发设备数" << forwardCount;
}

// 辅助函数：根据群ID获取群名
QString ChatServer::getGroupNameById(const QString &groupId)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT group_name FROM chat_group WHERE group_id=:group");
    query.bindValue(":group", groupId);
    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    return "";
}

// 辅助函数：校验用户是否在指定群中
bool ChatServer::isUserInGroup(const QString &username, const QString &groupId)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT 1 FROM group_member WHERE group_id=:group AND username=:user LIMIT 1");
    query.bindValue(":group", groupId);
    query.bindValue(":user", username);
    if (query.exec() && query.next()) {
        return true;
    }
    return false;
}

// 辅助函数
QString ChatServer::md5(const QString &str)
{
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(str.toUtf8());
    return hash.result().toHex();
}

QString ChatServer::genUUID()
{
    return QUuid::createUuid().toString().remove("{").remove("}").remove("-");
}

QList<DeviceInfo> ChatServer::getUserOnlineDevices(const QString &username)
{
    QList<DeviceInfo> validDevices;
    for (auto it = m_clients.constBegin(); it != m_clients.constEnd(); ++it) {
        const DeviceInfo &info = it.value();
        // 完整筛选条件
        if (info.username == username
            && info.online
            && it.key() != nullptr // 新增：判空
            && it.key()->state() == QTcpSocket::ConnectedState) {
            validDevices.append(info);
        }
    }
    // 调试日志：必加，看是否执行到这里
    qDebug() << "筛选后有效设备数：" << validDevices.size();
    return validDevices;
}

bool ChatServer::mergeImgSlice(const QString &msgId)
{
    if (!m_imgCtxMap.contains(msgId)) {
        LOG_WARNING(QString("mergeImgSlice: msgId not found: %1").arg(msgId));
        return false;
    }
    ImgTransferCtx &ctx = m_imgCtxMap[msgId];

    // 确保目录存在
    QFileInfo fileInfo(ctx.savePath);
    QDir dir = fileInfo.absoluteDir();
    if (!dir.exists()) {
        if (!dir.mkpath(dir.absolutePath())) {
            LOG_ERROR(QString("mergeImgSlice: cannot create directory: %1").arg(dir.absolutePath()));
            return false;
        }
    }

    QFile file(ctx.savePath);
    if (!file.open(QIODevice::WriteOnly)) {
        LOG_ERROR(QString("mergeImgSlice: cannot open file: %1, error: %2").arg(ctx.savePath).arg(file.errorString()));
        return false;
    }

    for (int i = 0; i < ctx.totalSlice; i++) {
        if (!ctx.sliceMap.contains(i)) {
            LOG_ERROR(QString("mergeImgSlice: missing slice %1/%2").arg(i).arg(ctx.totalSlice));
            file.close();
            file.remove();
            return false;
        }
        file.write(ctx.sliceMap[i]);
    }

    file.close();
    LOG_INFO(QString("mergeImgSlice: file saved successfully: %1").arg(ctx.savePath));
    return true;
}

bool ChatServer::isMsgCanRecall(const QString &msgId)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT send_time FROM chat_msg WHERE msg_id=:id");
    query.bindValue(":id", msgId);
    query.exec();
    if (query.next()) {
        QDateTime sendTime = query.value(0).toDateTime();
        // 使用配置的撤回超时时间
        return sendTime.secsTo(QDateTime::currentDateTime()) <= m_msgRecallTimeout;
    }
    return false;
}

void ChatServer::cleanTimeoutImgCtx()
{
    QList<QString> removeKeys;
    QDateTime now = QDateTime::currentDateTime();
    for (const QString &key : m_imgCtxMap.keys()) {
        ImgTransferCtx ctx = m_imgCtxMap.value(key);
        if (ctx.createTime.secsTo(now) > 5 * 60) { // 5分钟超时
            removeKeys.append(key);
            QFile file(ctx.savePath);
            if (file.exists()) file.remove();
        }
    }
    for (const QString &key : removeKeys) {
        m_imgCtxMap.remove(key);
    }
}
// 查询群列表
void ChatServer::handleGetMyGroups(QTcpSocket *socket, const QStringList &parts)
{
    // 1. 参数校验
    if (parts.size() < 2) {
        sendData(socket, QString("my_groups_reply|failed|参数错误：需传递用户名").toUtf8());
        qWarning() << "群列表请求参数错误：" << parts;
        return;
    }

    QString username = parts[1];
    if (username.isEmpty()) {
        sendData(socket, QString("my_groups_reply|failed|用户名不能为空").toUtf8());
        return;
    }

    // 2. 加锁保证线程安全（建议开启，避免并发问题）
    //QMutexLocker locker(&m_mutex);

    // 3. 查询用户所属的所有群（仅查group_id和group_name，确保字段纯净）
    QSqlQuery query(m_db);
    query.prepare("SELECT group_id, group_name FROM group_member WHERE username=:user");
    query.bindValue(":user", username);

    // 4. 处理查询失败
    if (!query.exec()) {
        QString errMsg = query.lastError().text();
        sendData(socket, QString("my_groups_reply|failed|查询群列表失败：%1").arg(errMsg).toUtf8());
        qCritical() << "查询用户群列表失败：" << errMsg << "，用户名：" << username;
        return;
    }

    // 5. 拼接群列表数据（严格保证单条格式为「群ID|群名」）
    QStringList groupDataList;
    while (query.next()) {
        QString groupId = query.value(0).toString().trimmed(); // 去除首尾空格
        QString groupName = query.value(1).toString().trimmed();

        // 群名兜底（空值时填充，保留纯数字群名）
        if (groupName.isEmpty()) {
            groupName = QString("未命名群<%1>").arg(groupId);
        }

        //核心修正：仅拼接「群ID|群名」，无多余字符
        groupDataList.append(QString("%1|%2").arg(groupId).arg(groupName));
    }

    // 6. 构造响应并发送（多个群用逗号分隔，格式：群1ID|群1名,群2ID|群2名）
    // 服务端发送群列表的正确代码
    QString groupData = groupDataList.join(',');
    // 保证整个 groupData 作为一个 parts 元素发送
    QString cmd = QString("my_groups_reply|success|%1").arg(groupData);
    sendData(socket, cmd.toUtf8());
    qInfo() << "返回用户群列表：" << username << "，群数量：" << groupDataList.size();
}

// 输入验证函数
bool ChatServer::validateUsername(const QString &username)
{
    if (username.isEmpty()) return false;
    if (username.length() > m_maxUsernameLength) return false;
    // 只允许字母、数字、下划线
    QRegularExpression regex("^[a-zA-Z0-9_]+$");
    return regex.match(username).hasMatch();
}

bool ChatServer::validatePassword(const QString &password)
{
    if (password.isEmpty()) return false;
    if (password.length() > m_maxPasswordLength) return false;
    return true;
}

bool ChatServer::validateNickname(const QString &nickname)
{
    if (nickname.isEmpty()) return false;
    if (nickname.length() > m_maxNicknameLength) return false;
    return true;
}

bool ChatServer::validateMessageContent(const QString &content)
{
    if (content.isEmpty()) return false;
    if (content.length() > m_maxMessageLength) return false;
    return true;
}

// 心跳检测
void ChatServer::checkHeartbeat()
{
    QDateTime now = QDateTime::currentDateTime();
    QList<QTcpSocket*> timeoutSockets;

    QMutexLocker locker(&m_mutex);
    for (auto it = m_lastHeartbeat.begin(); it != m_lastHeartbeat.end(); ++it) {
        // 120秒无心跳视为超时
        if (it.value().secsTo(now) > 120) {
            timeoutSockets.append(it.key());
        }
    }

    for (QTcpSocket *socket : timeoutSockets) {
        qDebug() << "客户端心跳超时，断开连接：" << socket->peerAddress().toString();
        socket->disconnectFromHost();
    }
}
