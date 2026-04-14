﻿﻿﻿#include "ChatClient.h"
#include <QDir>
#include <QCoreApplication>
#include <QFileInfo>
#include <QFile>
#include <QDialog>
#include <QByteArray>
#include <QSplitter>
#include <QMenu>
#include <QAction>
#include <QToolButton>
#include <QFrame>
#include <QUrl>
#include <QTextBlock>
#include <QSizePolicy>

namespace {

QString shortPreview(const QString &s, int maxLen = 200)
{
    if (s.size() <= maxLen)
        return s;
    return s.left(maxLen) + QStringLiteral("...");
}

} // namespace

QString ChatClient::recallReasonToText(const QString &reasonCode) const
{
    if (reasonCode == QLatin1String("ok") || reasonCode.isEmpty())
        return QStringLiteral("撤回成功");
    if (reasonCode == QLatin1String("timeout"))
        return QStringLiteral("消息已超过可撤回时限");
    if (reasonCode == QLatin1String("not_found"))
        return QStringLiteral("消息不存在或已被清理");
    if (reasonCode == QLatin1String("forbidden"))
        return QStringLiteral("无权限撤回该消息");
    if (reasonCode == QLatin1String("already_recalled"))
        return QStringLiteral("该消息已撤回");
    if (reasonCode == QLatin1String("invalid_chat"))
        return QStringLiteral("会话类型无效");
    if (reasonCode == QLatin1String("invalid_request"))
        return QStringLiteral("请求参数错误");
    return QStringLiteral("撤回失败：%1").arg(reasonCode);
}

void ChatClient::registerRecallableMessage(const QString &msgId, const QString &preview, bool isGroup, const QString &groupId)
{
    if (msgId.isEmpty()) {
        return;
    }
    for (RecallableMessage &item : m_recentRecallableMessages) {
        if (item.msgId == msgId) {
            item.preview = preview;
            item.isGroup = isGroup;
            item.groupId = groupId;
            return;
        }
    }
    RecallableMessage item;
    item.msgId = msgId;
    item.preview = preview;
    item.isGroup = isGroup;
    item.groupId = groupId;
    item.createdAt = QDateTime::currentDateTime();
    m_recentRecallableMessages.append(item);
    while (m_recentRecallableMessages.size() > 100) {
        m_recentRecallableMessages.removeFirst();
    }
}

void ChatClient::trackDisplayedMessageLine(const QString &msgId, const QString &lineText, const QString &recalledLineText)
{
    if (msgId.isEmpty() || lineText.isEmpty() || recalledLineText.isEmpty()) {
        return;
    }
    DisplayedMessageLine item;
    item.lineText = lineText;
    item.recalledLineText = recalledLineText;
    m_displayedMessageLineMap.insert(msgId, item);
}

bool ChatClient::replaceDisplayedMessageLineWithRecall(const QString &msgId)
{
    if (!m_displayedMessageLineMap.contains(msgId)) {
        return false;
    }
    DisplayedMessageLine item = m_displayedMessageLineMap.value(msgId);
    if (item.recalled) {
        return true;
    }
    QTextDocument *doc = m_teChatLog->document();
    QTextCursor cursor(doc);
    cursor = doc->find(item.lineText, cursor);
    if (cursor.isNull()) {
        return false;
    }
    cursor.beginEditBlock();
    cursor.removeSelectedText();
    cursor.insertText(item.recalledLineText);
    cursor.endEditBlock();

    item.recalled = true;
    m_displayedMessageLineMap.insert(msgId, item);
    return true;
}

void ChatClient::trackDisplayedImageBlock(const QString &msgId, const QString &headerLine, const QString &recalledLineText)
{
    if (msgId.isEmpty() || headerLine.isEmpty() || recalledLineText.isEmpty()) {
        return;
    }
    DisplayedImageBlock item;
    item.headerLine = headerLine;
    item.recalledLineText = recalledLineText;
    m_displayedImageBlockMap.insert(msgId, item);
}

bool ChatClient::replaceDisplayedImageBlockWithRecall(const QString &msgId)
{
    if (!m_displayedImageBlockMap.contains(msgId)) {
        return false;
    }
    DisplayedImageBlock item = m_displayedImageBlockMap.value(msgId);
    if (item.recalled) {
        return true;
    }

    QTextDocument *doc = m_teChatLog->document();
    QTextCursor foundCursor = doc->find(item.headerLine);
    if (foundCursor.isNull()) {
        return false;
    }

    // 按块删除，确保图片锚点对象被彻底移除
    QTextCursor replaceCursor(foundCursor.block());
    for (int i = 0; i < 3; ++i) {
        if (!replaceCursor.block().isValid()) {
            break;
        }
        replaceCursor.select(QTextCursor::BlockUnderCursor);
        replaceCursor.removeSelectedText();
        if (replaceCursor.position() < doc->characterCount() - 1) {
            replaceCursor.deleteChar();
        }
    }
    replaceCursor.insertText(item.recalledLineText + QLatin1Char('\n'));

    item.recalled = true;
    m_displayedImageBlockMap.insert(msgId, item);
    return true;
}

ChatClient::ChatClient(QWidget *parent)
    : QWidget(parent)
{
    // 新增：初始化消息ID变量
    m_lastPrivateMsgId = "";
    m_lastGroupMsgId = "";
    m_lastChatType = "";

    // 加载客户端配置
    ClientConfig *config = ClientConfig::instance();
    // 使用应用程序所在目录作为配置文件的基准路径
    QString appDir = QCoreApplication::applicationDirPath();
    QString configPath = QDir(appDir).absoluteFilePath("config/client.conf");
    qDebug() << "尝试加载配置文件：" << configPath;
    if (!config->loadConfig(configPath)) {
        qDebug() << "无法加载配置文件，使用默认配置";
    } else {
        qDebug() << "配置文件加载成功";
        qDebug() << "图片共享路径：" << config->imgSharedPath();
    }

    // 初始化TCP客户端
    m_tcpSocket = new QTcpSocket(this);
    connect(m_tcpSocket, &QTcpSocket::connected, this, &ChatClient::onConnected);
    connect(m_tcpSocket, &QTcpSocket::disconnected, this, &ChatClient::onDisconnected);
    connect(m_tcpSocket, &QTcpSocket::readyRead, this, &ChatClient::onReadyRead);

    // 获取设备ID
    m_deviceId = getDeviceId();

    // 初始化UI
    initUI();

    // 初始化心跳定时器（30秒间隔）
    m_heartbeatTimer = new QTimer(this);
    connect(m_heartbeatTimer, &QTimer::timeout, this, &ChatClient::sendHeartbeat);
    m_heartbeatTimer->start(30 * 1000);

    // 连接服务端
    m_tcpSocket->connectToHost(config->serverHost(), config->serverPort());

}

ChatClient::~ChatClient()
{
    if (m_tcpSocket->state() == QTcpSocket::ConnectedState) {
        // 发送登出指令
        QString cmd = QString("logout|%1|%2").arg(m_username).arg(m_deviceId);
        sendData(cmd.toUtf8());
        m_tcpSocket->disconnectFromHost();
    }
}

void ChatClient::initUI()
{
    this->setWindowTitle("即时通讯系统");
    this->resize(960, 640);

    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 登录界面
    initLoginUI();
    // 主界面（初始隐藏）
    initMainUI();
    m_mainWidget->setVisible(false);

    mainLayout->addWidget(m_loginWidget);
    mainLayout->addWidget(m_mainWidget);
}

void ChatClient::initLoginUI()
{
    m_loginWidget = new QWidget(this);
    QVBoxLayout *outerLayout = new QVBoxLayout(m_loginWidget);
    outerLayout->setContentsMargins(24, 24, 24, 24);
    outerLayout->addStretch();

    QWidget *formPanel = new QWidget(m_loginWidget);
    formPanel->setMinimumWidth(560);
    formPanel->setMaximumWidth(680);
    formPanel->setStyleSheet(QStringLiteral(
        "QWidget { background: #f7f9fb; border: 1px solid #dbe3ea; border-radius: 10px; }"
        "QLabel { border: none; background: transparent; color: #2f3b4a; font-size: 14px; }"
        "QLineEdit { border: 1px solid #cfd9e3; border-radius: 6px; padding: 8px 10px; font-size: 14px; background: #ffffff; }"
        "QLineEdit:focus { border: 1px solid #4a90d9; }"
        "QPushButton { border: 1px solid #c9d4df; border-radius: 6px; background: #ffffff; font-size: 14px; }"
        "QPushButton:hover { background: #f3f7fb; }"
        "QPushButton:pressed { background: #e9f1f8; }"));
    QGridLayout *gridLayout = new QGridLayout(formPanel);
    gridLayout->setContentsMargins(28, 26, 28, 26);
    gridLayout->setHorizontalSpacing(16);
    gridLayout->setVerticalSpacing(18);
    gridLayout->setColumnStretch(0, 0);
    gridLayout->setColumnStretch(1, 1);

    // 控件
    QLabel *lblUsername = new QLabel("用户名：", formPanel);
    QLabel *lblPassword = new QLabel("密码：", formPanel);
    m_leUsername = new QLineEdit(formPanel);
    m_lePassword = new QLineEdit(formPanel);
    m_leUsername->setMinimumWidth(360);
    m_leUsername->setMinimumHeight(40);
    m_lePassword->setMinimumHeight(40);
    m_leUsername->setPlaceholderText(QStringLiteral("请输入用户名"));
    m_lePassword->setPlaceholderText(QStringLiteral("请输入密码"));
    m_lePassword->setEchoMode(QLineEdit::Password);
    m_btnRegister = new QPushButton("注册", formPanel);
    m_btnLogin = new QPushButton("登录", formPanel);
    m_btnRegister->setMinimumHeight(40);
    m_btnLogin->setMinimumHeight(40);
    m_btnRegister->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_btnLogin->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    // 布局（仅登录页表单区域）
    gridLayout->addWidget(lblUsername, 0, 0);
    gridLayout->addWidget(m_leUsername, 0, 1);
    gridLayout->addWidget(lblPassword, 1, 0);
    gridLayout->addWidget(m_lePassword, 1, 1);
    gridLayout->addWidget(m_btnRegister, 2, 0);
    gridLayout->addWidget(m_btnLogin, 2, 1);

    outerLayout->addWidget(formPanel, 0, Qt::AlignHCenter);
    outerLayout->addStretch();

    // 信号绑定
    connect(m_btnRegister, &QPushButton::clicked, this, &ChatClient::onRegisterClicked);
    connect(m_btnLogin, &QPushButton::clicked, this, &ChatClient::onLoginClicked);
}

void ChatClient::initMainUI()
{
    m_mainWidget = new QWidget(this);
    QHBoxLayout *outerLayout = new QHBoxLayout(m_mainWidget);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    QSplitter *splitter = new QSplitter(Qt::Horizontal, m_mainWidget);
    outerLayout->addWidget(splitter);

    // -------- 第1栏：窄导航条（方案A：功能进「更多」菜单）--------
    auto *navRail = new QFrame(m_mainWidget);
    navRail->setObjectName(QStringLiteral("navRail"));
    navRail->setFixedWidth(64);
    navRail->setFrameShape(QFrame::NoFrame);
    auto *navLay = new QVBoxLayout(navRail);
    navLay->setContentsMargins(6, 12, 6, 12);
    navLay->setSpacing(8);

    auto *tbSessions = new QToolButton(navRail);
    tbSessions->setText(QStringLiteral("会话"));
    tbSessions->setToolButtonStyle(Qt::ToolButtonTextOnly);
    tbSessions->setCheckable(true);
    tbSessions->setChecked(true);
    tbSessions->setMinimumHeight(52);
    tbSessions->setToolTip(QStringLiteral("会话列表（好友 / 群）"));

    auto *tbMore = new QToolButton(navRail);
    tbMore->setText(QStringLiteral("更多"));
    tbMore->setToolButtonStyle(Qt::ToolButtonTextOnly);
    tbMore->setPopupMode(QToolButton::InstantPopup);
    tbMore->setMinimumHeight(44);
    tbMore->setToolTip(QStringLiteral("好友与群聊管理"));

    auto *menuMore = new QMenu(tbMore);
    QMenu *menuFriends = menuMore->addMenu(QStringLiteral("好友"));
    QAction *actFriendApply = menuFriends->addAction(QStringLiteral("添加好友"));
    QAction *actFriendDelete = menuFriends->addAction(QStringLiteral("删除好友"));
    QAction *actRefreshFriend = menuFriends->addAction(QStringLiteral("刷新好友列表"));
    QAction *actFriendApplyList = menuFriends->addAction(QStringLiteral("好友申请"));

    QMenu *menuGroups = menuMore->addMenu(QStringLiteral("群聊"));
    QAction *actCreateGroup = menuGroups->addAction(QStringLiteral("创建群聊"));
    QAction *actRefreshGroups = menuGroups->addAction(QStringLiteral("刷新群列表"));
    QAction *actAddMember = menuGroups->addAction(QStringLiteral("添加群成员"));
    QAction *actGroupMembers = menuGroups->addAction(QStringLiteral("群成员"));
    QAction *actRemoveMember = menuGroups->addAction(QStringLiteral("删除群成员"));
    QAction *actGroupQuit = menuGroups->addAction(QStringLiteral("退出群聊"));
    QAction *actGroupDismiss = menuGroups->addAction(QStringLiteral("解散群聊"));

    menuMore->addSeparator();
    QAction *actLogout = menuMore->addAction(QStringLiteral("退出登录"));
    tbMore->setMenu(menuMore);

    navLay->addWidget(tbSessions);
    navLay->addStretch();
    navLay->addWidget(tbMore);

    // -------- 第2栏：好友 / 群列表 --------
    auto *listPanel = new QWidget(m_mainWidget);
    auto *listLay = new QVBoxLayout(listPanel);
    listLay->setContentsMargins(0, 0, 0, 0);
    listLay->setSpacing(0);

    m_tabWidget = new QTabWidget(listPanel);
    m_tabWidget->setDocumentMode(true);
    m_lwFriends = new QListWidget(m_tabWidget);
    m_lwGroups = new QListWidget(m_tabWidget);
    m_tabWidget->addTab(m_lwFriends, QStringLiteral("好友"));
    m_tabWidget->addTab(m_lwGroups, QStringLiteral("群聊"));
    listLay->addWidget(m_tabWidget);
    listPanel->setMinimumWidth(200);
    listPanel->setMaximumWidth(380);

    // -------- 第3栏：标题 + 消息 + 输入 --------
    auto *chatPanel = new QWidget(m_mainWidget);
    auto *chatLay = new QVBoxLayout(chatPanel);
    chatLay->setContentsMargins(8, 8, 8, 8);
    chatLay->setSpacing(6);

    m_lblChatHeader = new QLabel(chatPanel);
    m_lblChatHeader->setObjectName(QStringLiteral("chatHeader"));
    m_lblChatHeader->setMinimumHeight(40);
    m_lblChatHeader->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_lblChatHeader->setText(QStringLiteral("请选择好友或群聊开始会话"));

    m_teChatLog = new QTextBrowser(chatPanel);
    m_teChatLog->setReadOnly(true);
    m_teChatLog->setOpenLinks(false);
    m_teChatLog->setOpenExternalLinks(false);
    connect(m_teChatLog, &QTextBrowser::anchorClicked, this, [this](const QUrl &url) {
        QString localPath;
        if (url.isLocalFile() || url.scheme() == QLatin1String("file")) {
            localPath = url.toLocalFile();
        } else if (url.scheme() == QLatin1String("imgview")) {
            const QString encodedPath = url.toString().mid(QStringLiteral("imgview:").size());
            localPath = QUrl::fromPercentEncoding(encodedPath.toUtf8());
        }
        if (localPath.isEmpty()) {
            return;
        }
        showImageViewer(localPath);
    });

    auto *inputWidget = new QWidget(chatPanel);
    auto *inputHLayout = new QHBoxLayout(inputWidget);
    inputHLayout->setSpacing(6);
    m_leInputMsg = new QLineEdit(chatPanel);
    m_leInputMsg->setPlaceholderText(QStringLiteral("输入消息…"));
    m_btnGroupMsg = new QPushButton(QStringLiteral("发群消息"), chatPanel);
    m_btnSendMsg = new QPushButton(QStringLiteral("发送"), chatPanel);
    m_btnSendImg = new QPushButton(QStringLiteral("图片"), chatPanel);
    m_btnRecallMsg = new QPushButton(QStringLiteral("撤回"), chatPanel);
    m_btnHistoryMsg = new QPushButton(QStringLiteral("历史"), chatPanel);
    m_btnForwardMsg = new QPushButton(QStringLiteral("转发"), chatPanel);
    inputHLayout->addWidget(m_btnGroupMsg);
    inputHLayout->addWidget(m_leInputMsg, 1);
    inputHLayout->addWidget(m_btnForwardMsg);
    inputHLayout->addWidget(m_btnSendMsg);
    inputHLayout->addWidget(m_btnSendImg);
    inputHLayout->addWidget(m_btnRecallMsg);
    inputHLayout->addWidget(m_btnHistoryMsg);

    chatLay->addWidget(m_lblChatHeader);
    chatLay->addWidget(m_teChatLog, 1);
    chatLay->addWidget(inputWidget);

    splitter->addWidget(navRail);
    splitter->addWidget(listPanel);
    splitter->addWidget(chatPanel);
    splitter->setCollapsible(0, false);
    splitter->setCollapsible(1, false);
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 0);
    splitter->setStretchFactor(2, 1);
    splitter->setSizes(QList<int>() << 64 << 260 << 620);

    m_mainWidget->setStyleSheet(
        QStringLiteral(
            "QWidget#navRail { background-color: #eceff2; border-right: 1px solid #d8dee4; }"
            "QLabel#chatHeader { font-size: 14px; font-weight: 600; padding: 8px 10px; "
            "background: #fafbfc; border: 1px solid #e1e4e8; border-radius: 6px; color: #24292f; }"
            "QSplitter::handle { background: #e1e4e8; width: 2px; }"
            "QTabWidget::pane { border: 1px solid #e1e4e8; border-radius: 4px; top: -1px; }"
            "QPushButton { padding: 6px 10px; border-radius: 4px; }"
            "QLineEdit { padding: 6px 8px; border-radius: 4px; border: 1px solid #d0d7de; }"));

    connect(m_lwFriends, &QListWidget::itemClicked, this, &ChatClient::onFriendItemClicked);
    connect(m_lwGroups, &QListWidget::itemClicked, this, &ChatClient::onGroupItemClicked);

    connect(actFriendApply, &QAction::triggered, this, &ChatClient::onFriendApplyClicked);
    connect(actFriendDelete, &QAction::triggered, this, &ChatClient::onFriendDeleteClicked);
    connect(actRefreshFriend, &QAction::triggered, this, &ChatClient::onRefreshFriendListClicked);
    connect(actFriendApplyList, &QAction::triggered, this, &ChatClient::onFriendApplyListClicked);
    connect(actCreateGroup, &QAction::triggered, this, &ChatClient::onCreateGroupClicked);
    connect(actRefreshGroups, &QAction::triggered, this, &ChatClient::onRefreshGroupListClicked);
    connect(actAddMember, &QAction::triggered, this, &ChatClient::onAddGroupMemberClicked);
    connect(actGroupMembers, &QAction::triggered, this, &ChatClient::onGroupMembersClicked);
    connect(actRemoveMember, &QAction::triggered, this, &ChatClient::onGroupRemoveMemberClicked);
    connect(actGroupQuit, &QAction::triggered, this, &ChatClient::onGroupQuitClicked);
    connect(actGroupDismiss, &QAction::triggered, this, &ChatClient::onGroupDismissClicked);
    connect(actLogout, &QAction::triggered, this, &ChatClient::onLogoutClicked);

    connect(m_btnSendMsg, &QPushButton::clicked, this, &ChatClient::onSendMsgClicked);
    connect(m_btnSendImg, &QPushButton::clicked, this, &ChatClient::onSendImgClicked);
    connect(m_btnRecallMsg, &QPushButton::clicked, this, &ChatClient::onRecallMsgClicked);
    connect(m_btnHistoryMsg, &QPushButton::clicked, this, &ChatClient::onHistoryMsgClicked);
    connect(m_btnForwardMsg, &QPushButton::clicked, this, &ChatClient::onForwardMsgClicked);
    connect(m_btnGroupMsg, &QPushButton::clicked, this, &ChatClient::onGroupMsgClicked);
}

void ChatClient::updateChatHeader()
{
    if (!m_lblChatHeader)
        return;
    if (m_currentChatUser.isEmpty()) {
        m_lblChatHeader->setText(QStringLiteral("请选择好友或群聊开始会话"));
        return;
    }
    if (m_isGroupChat) {
        const QString gid = getSelectedGroupId();
        const QString gname = getSelectedGroupName();
        m_lblChatHeader->setText(QStringLiteral("群聊 · %1").arg(gname.isEmpty() ? gid : gname));
    } else {
        m_lblChatHeader->setText(QStringLiteral("与 %1 私聊").arg(m_currentChatUser));
    }
}

// 网络连接成功
void ChatClient::onConnected()
{
    m_teChatLog->append(QString("[%1] 【系统】已连接到服务端").arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
}

// 断开连接
void ChatClient::onDisconnected()
{
    m_teChatLog->append(QString("[%1] 【系统】与服务端断开连接").arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
    m_loginWidget->setVisible(true);
    m_mainWidget->setVisible(false);
    m_leInputMsg->setEnabled(false);
    m_btnSendMsg->setEnabled(false);
    m_btnSendImg->setEnabled(false);
}

// 发送数据（解决粘包）
void ChatClient::sendData(const QByteArray &data)
{
    if (!m_tcpSocket || m_tcpSocket->state() != QTcpSocket::ConnectedState) {
        QMessageBox::warning(this, "错误", "未连接到服务端！");
        return;
    }

    quint32 len = static_cast<quint32>(data.size());
    QByteArray sendBuffer;
    sendBuffer.append(reinterpret_cast<const char*>(&len), sizeof(quint32));
    sendBuffer.append(data);
    m_tcpSocket->write(sendBuffer);
}

// 接收数据
void ChatClient::onReadyRead()
{
    static QByteArray buffer;
    buffer.append(m_tcpSocket->readAll());

    const qsizetype headerSize = static_cast<qsizetype>(sizeof(quint32));
    while (buffer.size() >= headerSize) {
        quint32 dataLen = 0;
        memcpy(&dataLen, buffer.constData(), sizeof(quint32));
        const qsizetype packetSize = headerSize + static_cast<qsizetype>(dataLen);
        if (buffer.size() < packetSize) break;

        QByteArray realData = buffer.mid(headerSize, static_cast<qsizetype>(dataLen));
        buffer.remove(0, packetSize);

        if (realData.startsWith("img_data_slice|")) {
            handleImageDataSlice(realData);
            continue;
        }

        // 解析数据
        QString dataStr = QString::fromUtf8(realData);
        QStringList parts = dataStr.split('|');
        if (parts.isEmpty()) continue;

        QString cmd = parts[0];
        if (cmd == "group_msg_reply") {
            handleGroupMsgReply(parts);
        }
        else if (cmd == "my_groups_reply") {
            handleMyGroupsReply(parts); // 调用完善后的处理函数
        }
        // ========== 处理添加群成员响应 ==========
        else if (cmd == "group_add_reply") {
            handleGroupAddReply(parts);
        }
        // ========== 处理被添加到群的通知 ==========
        else if (cmd == "group_add_notify") {
            handleGroupAddNotify(parts);
        }
        else if (cmd == "msg_reply") {
            QString status = parts[1];
            if (status == "success") {
                QString msgId = parts[2]; // 服务端返回的唯一消息ID
                QString msg = parts[3];

                // 根据最后消息类型，记录对应的msgId
                if (m_lastChatType == "private") {
                    m_lastPrivateMsgId = msgId;
                }

                // 显示之前待发送的消息内容
                if (!m_pendingMsgContent.isEmpty()) {
                    const QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
                    const QString lineText = QString("[%1] 我：%2").arg(timeStr).arg(m_pendingMsgContent);
                    const QString recalledLineText = QString("[%1] 我：该消息已撤回").arg(timeStr);
                    m_teChatLog->append(lineText);
                    trackDisplayedMessageLine(msgId, lineText, recalledLineText);
                    if (!m_isGroupChat && !m_currentChatUser.isEmpty()) {
                        m_lastMsgAnchor.msgId = msgId;
                        m_lastMsgAnchor.sender = m_username;
                        m_lastMsgAnchor.preview = shortPreview(m_pendingMsgContent);
                        m_lastMsgAnchor.isGroup = false;
                        m_lastMsgAnchor.groupId.clear();
                    }
                    registerRecallableMessage(msgId, shortPreview(m_pendingMsgContent), false, QString());
                    // 清空待发送消息
                    m_pendingMsgContent.clear();
                    m_pendingMsgType.clear();
                }

                // 显示系统提示（可选）
                // m_teChatLog->append(QString("[%1] 【系统】%2（消息ID：%3）")
                //                         .arg(QDateTime::currentDateTime().toString("HH:mm:ss"))
                //                         .arg(msg)
                //                         .arg(msgId));
            } else {
                QMessageBox::warning(this, "发送失败", parts[2]);
                // 清空待发送消息（发送失败）
                m_pendingMsgContent.clear();
                m_pendingMsgType.clear();
            }
        }
        // 注册回复
        else if (cmd == "register_reply") {
            QString status = parts[1];
            QString msg = parts[2];
            if (status == "success") {
                QMessageBox::information(this, "注册成功", msg);
            } else {
                QMessageBox::warning(this, "注册失败", msg);
            }
        }
        // 登录回复
        else if (cmd == "login_reply") {
            QString status = parts[1];
            QString msg = parts[2];
            if (status == "success") {
                m_username = m_leUsername->text().trimmed();
                m_loginWidget->setVisible(false);
                m_mainWidget->setVisible(true);
                m_leInputMsg->setEnabled(true);
                m_btnSendMsg->setEnabled(true);
                m_btnSendImg->setEnabled(true);
                updateChatHeader();
                // 显示在线设备数
                m_teChatLog->append(QString("[%1] 【系统】%2").arg(
                    QDateTime::currentDateTime().toString("HH:mm:ss"),
                    msg
                    ));
                // 登录成功后自动刷新好友与群聊列表
                onRefreshFriendListClicked();
                requestMyGroups();
                QMessageBox::information(this, "登录成功", msg);
            } else {
                QMessageBox::warning(this, "登录失败", msg);
            }
        }
        // 好友列表
        else if (cmd == "friend_list_reply") {
            if (parts[1] == "success") {
                m_lwFriends->clear();
                QStringList friends = parts[2].split(",");
                for (const QString &friendName : friends) {
                    if (!friendName.isEmpty()) {
                        m_lwFriends->addItem(friendName);
                    }
                }
            }
        }
        // 文本消息
        else if (cmd == "text_msg") {
            if (parts.size() < 5)
                continue;
            QString msgId = parts[1];
            QString from = parts[2];
            QString to = parts[3];
            QString content = parts[4];
            const QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
            if (!m_isGroupChat && !m_currentChatUser.isEmpty()) {
                const bool involved = (from == m_currentChatUser && to == m_username)
                    || (from == m_username && to == m_currentChatUser);
                if (involved) {
                    m_lastMsgAnchor.msgId = msgId;
                    m_lastMsgAnchor.sender = from;
                    m_lastMsgAnchor.preview = shortPreview(content);
                    m_lastMsgAnchor.isGroup = false;
                    m_lastMsgAnchor.groupId.clear();
                }
            }
            const QString lineText = QString("[%1] %2：%3").arg(timeStr).arg(from).arg(content);
            const QString recalledLineText = QString("[%1] %2：该消息已撤回").arg(timeStr).arg(from);
            m_teChatLog->append(lineText);
            trackDisplayedMessageLine(msgId, lineText, recalledLineText);
            if (from == m_username) {
                registerRecallableMessage(msgId, shortPreview(content), false, QString());
            }
        }
        // 图片消息
        else if (cmd == "img_msg") {
            QString msgId = parts[1];
            QString from = parts[2];
            QString to = parts[3];
            QString imgPath = parts[4];
            Q_UNUSED(to);
            if (m_displayedImageMsgIds.contains(msgId)) {
                // 同一条图片已在本端显示过，忽略重复回推
                continue;
            }
            PendingImageInfo info;
            info.from = from;
            info.isGroup = false;
            m_pendingImageInfoMap.insert(msgId, info);
            requestImageFetch(msgId, imgPath);
        }
        // 群图片消息
        else if (cmd == "group_img") {
            QString msgId = parts[1];
            QString groupId = parts[2];
            QString from = parts[3];
            QString imgPath = parts[4];
            if (m_displayedImageMsgIds.contains(msgId)) {
                // 同一条图片已在本端显示过，忽略重复回推
                continue;
            }
            PendingImageInfo info;
            info.from = from;
            info.isGroup = true;
            info.groupId = groupId;
            m_pendingImageInfoMap.insert(msgId, info);
            requestImageFetch(msgId, imgPath);
        }
        else if (cmd == "img_data_begin") {
            handleImageDataBegin(parts);
        }
        else if (cmd == "img_data_end") {
            handleImageDataEnd(parts);
        }
        // 图片回复
        else if (cmd == "img_reply") {
            QString status = parts[1];
            QString msgId = parts[2];
            if (status == "success") {
                m_imgTotalSlice = parts[3].toInt();
                m_teChatLog->append(QString("[%1] 【图片】开始分片传输（总分片：%2）").arg(QDateTime::currentDateTime().toString("HH:mm:ss")).arg(m_imgTotalSlice));
                for (int i = 0; i < m_imgTotalSlice; i++) {
                    QTimer::singleShot(i * 50, this, [=]() { onSendImgSlice(i); });
                }
            } else {
                QString err = parts[3];
                QMessageBox::warning(this, "图片传输失败", err);
            }
        }
        else if (cmd == "msg_recall_reply") {
            if (parts.size() < 5)
                continue;
            const QString requestId = parts[1];
            const QString status = parts[2];
            const QString msgId = parts[3];
            const QString reasonCode = parts[4];
            const QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
            PendingRecall pending = m_pendingRecallMap.value(requestId);
            m_pendingRecallMap.remove(requestId);

            if (status == "success") {
                for (RecallableMessage &item : m_recentRecallableMessages) {
                    if (item.msgId == msgId) {
                        item.recalled = true;
                        break;
                    }
                }
                if (!replaceDisplayedImageBlockWithRecall(msgId) && !replaceDisplayedMessageLineWithRecall(msgId)) {
                    m_teChatLog->append(QString("[%1] 【系统】你撤回了一条消息").arg(timeStr));
                }
            } else {
                const QString reasonText = recallReasonToText(reasonCode);
                if (!pending.msgId.isEmpty()) {
                    m_teChatLog->append(QString("[%1] 【系统】撤回失败（%2），已恢复：%3")
                                            .arg(timeStr)
                                            .arg(reasonText)
                                            .arg(pending.preview));
                } else {
                    m_teChatLog->append(QString("[%1] 【系统】撤回失败：%2")
                                            .arg(timeStr)
                                            .arg(reasonText));
                }
            }
        }
        else if (cmd == "msg_recall_notify") {
            if (parts.size() < 6)
                continue;
            QString msgId = parts[2];
            QString sender = parts[3];
            QString chatType = parts[4];
            const QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
            if (chatType == "private") {
                if (!replaceDisplayedImageBlockWithRecall(msgId) && !replaceDisplayedMessageLineWithRecall(msgId)) {
                    m_teChatLog->append(QString("[%1] 【系统】%2 撤回了一条私聊消息")
                                            .arg(timeStr)
                                            .arg(sender));
                }
            } else if (chatType == "group") {
                QString groupId = parts[5];
                if (!replaceDisplayedImageBlockWithRecall(msgId) && !replaceDisplayedMessageLineWithRecall(msgId)) {
                    m_teChatLog->append(QString("[%1] 【系统】%2 在群<%3>中撤回了一条消息")
                                            .arg(timeStr)
                                            .arg(sender)
                                            .arg(groupId));
                }
            }
            for (RecallableMessage &item : m_recentRecallableMessages) {
                if (item.msgId == msgId) {
                    item.recalled = true;
                    break;
                }
            }
        }
        // 其他指令处理
        else if (cmd == "friend_apply_notify") {
            QString sender = parts[1];
            QMessageBox::information(this, "好友申请", QString("%1 请求添加你为好友").arg(sender));
        }
        else if (cmd == "group_create_reply") {
                handleGroupCreateReply(parts);
            }
        else if (cmd == "device_login_notify") {
            QString username = parts[1];
            QString devId = parts[2];
            m_teChatLog->append(QString("[%1] 【系统】%2 的账号在新设备（ID：%3）登录").arg(
                QDateTime::currentDateTime().toString("HH:mm:ss"),
                username,
                devId
                ));
        }
        // 新增：处理被踢下线通知
        else if (cmd == "kick_out") {
            QString msg = parts[1];
            QMessageBox::critical(this, "下线通知", msg);
            // 强制登出
            onLogoutClicked();
        }
        // ChatClient.cpp 的 onReadyRead 函数中新增
        else if (cmd == "group_msg_notify") {
            if (parts.size() < 6) return;
            QString groupId = parts[1];
            QString groupName = parts[2];
            QString msgId = parts[3];
            QString sender = parts[4];
            QString content = parts[5];

            // 本地显示收到的群消息
            QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
            if (m_lastChatType == "group") {
                m_lastGroupMsgId = msgId;
            }
            if (m_isGroupChat && groupId == getSelectedGroupId()) {
                m_lastMsgAnchor.msgId = msgId;
                m_lastMsgAnchor.sender = sender;
                m_lastMsgAnchor.preview = shortPreview(content);
                m_lastMsgAnchor.isGroup = true;
                m_lastMsgAnchor.groupId = groupId;
            }
            const QString lineText = QString("[%1] %2（群<%3>）：%4")
                                         .arg(timeStr)
                                         .arg(sender)
                                         .arg(groupName)
                                         .arg(content);
            const QString recalledLineText = QString("[%1] %2（群<%3>）：该消息已撤回")
                                                 .arg(timeStr)
                                                 .arg(sender)
                                                 .arg(groupName);
            m_teChatLog->append(lineText);
            trackDisplayedMessageLine(msgId, lineText, recalledLineText);
            if (sender == m_username) {
                registerRecallableMessage(msgId, shortPreview(content), true, groupId);
            }
        }
        // 好友申请列表响应
        else if (cmd == "friend_apply_list_reply") {
            handleFriendApplyListReply(parts);
        }
        // 同意好友申请响应
        else if (cmd == "friend_accept_reply") {
            handleFriendAcceptReply(parts);
        }
        // 拒绝好友申请响应
        else if (cmd == "friend_reject_reply") {
            handleFriendRejectReply(parts);
        }
        // 好友申请被同意通知
        else if (cmd == "friend_accept_notify") {
            handleFriendAcceptNotify(parts);
        }
        // 好友申请被拒绝通知
        else if (cmd == "friend_reject_notify") {
            handleFriendRejectNotify(parts);
        }
        // 历史消息响应
        else if (cmd == "history_msg_reply") {
            handleHistoryMsgReply(parts);
        }
        // 群成员列表响应
        else if (cmd == "group_members_reply") {
            handleGroupMembersReply(parts);
        }
        // 删除群成员响应
        else if (cmd == "group_remove_reply") {
            handleGroupRemoveReply(parts);
        }
        // 退出群聊响应
        else if (cmd == "group_quit_reply") {
            handleGroupQuitReply(parts);
        }
        // 解散群聊响应
        else if (cmd == "group_dismiss_reply") {
            handleGroupDismissReply(parts);
        }
        // 被移除群通知
        else if (cmd == "group_remove_notify") {
            handleGroupRemoveNotify(parts);
        }
        // 群解散通知
        else if (cmd == "group_dismiss_notify") {
            handleGroupDismissNotify(parts);
        }
        // 心跳响应
        else if (cmd == "pong") {
            // 心跳响应，无需处理
            qDebug() << "收到心跳响应";
        }
    }
}

// 注册按钮
void ChatClient::onRegisterClicked()
{
    QString username = m_leUsername->text().trimmed();
    QString password = m_lePassword->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "错误", "用户名/密码不能为空！");
        return;
    }

    QString cmd = QString("register|%1|%2").arg(username).arg(password);
    sendData(cmd.toUtf8());
}

// 登录按钮
void ChatClient::onLoginClicked()
{
    QString username = m_leUsername->text().trimmed();
    QString password = m_lePassword->text().trimmed();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "错误", "用户名/密码不能为空！");
        return;
    }

    QString cmd = QString("login|%1|%2|%3").arg(username).arg(password).arg(m_deviceId);
    sendData(cmd.toUtf8());
}

// 退出登录
void ChatClient::onLogoutClicked()
{
    QString cmd = QString("logout|%1|%2").arg(m_username).arg(m_deviceId);
    sendData(cmd.toUtf8());
    m_loginWidget->setVisible(true);
    m_mainWidget->setVisible(false);
    m_leUsername->clear();
    m_lePassword->clear();
    m_teChatLog->clear();
    m_displayedImageMsgIds.clear();
    m_displayedMessageLineMap.clear();
    m_displayedImageBlockMap.clear();
    m_recentRecallableMessages.clear();
    m_pendingRecallMap.clear();
    m_lwFriends->clear();
    m_lwGroups->clear();
}

// 添加好友
void ChatClient::onFriendApplyClicked()
{
    QString friendName = QInputDialog::getText(this, "添加好友", "输入好友用户名：");
    if (friendName.isEmpty() || friendName == m_username) {
        QMessageBox::warning(this, "错误", "输入无效！");
        return;
    }

    QString cmd = QString("friend_apply|%1|%2").arg(m_username).arg(friendName);
    sendData(cmd.toUtf8());
}

// 删除好友
void ChatClient::onFriendDeleteClicked()
{
    QListWidgetItem *item = m_lwFriends->currentItem();
    if (!item) {
        QMessageBox::warning(this, "错误", "请选择要删除的好友！");
        return;
    }

    QString friendName = item->text();
    QString cmd = QString("friend_delete|%1|%2").arg(m_username).arg(friendName);
    sendData(cmd.toUtf8());
    // 刷新列表
    onRefreshFriendListClicked();
}

// 刷新好友列表
void ChatClient::onRefreshFriendListClicked()
{
    QString cmd = QString("friend_list|%1").arg(m_username);
    sendData(cmd.toUtf8());
}

// 创建群聊按钮点击事件
void ChatClient::onCreateGroupClicked()
{
    // 1. 前置校验：是否连接服务器
    if (m_tcpSocket->state() != QTcpSocket::ConnectedState) {
        QMessageBox::warning(this, "操作失败", "未连接到服务器，请先连接！");
        return;
    }
    // 2. 前置校验：是否已登录
    if (m_username.isEmpty()) {
        QMessageBox::warning(this, "操作失败", "请先登录后再创建群聊！");
        return;
    }
    // 3. 弹出输入框获取群名称
    bool isOk = false;
    QString groupName = QInputDialog::getText(this,
                                              "创建群聊",
                                              "请输入群名称：",
                                              QLineEdit::Normal,
                                              "",
                                              &isOk);
    if (!isOk || groupName.trimmed().isEmpty()) {
        if (!isOk) return; // 取消输入不提示
        QMessageBox::warning(this, "输入错误", "群名称不能为空！");
        return;
    }
    // 4. 构造创建群聊指令：group_create|创建者|群名
    QString cmd = QString("group_create|%1|%2").arg(m_username).arg(groupName.trimmed());
    // 5. 发送请求
    sendData(cmd.toUtf8());
    QMessageBox::information(this, "提示", "创建群聊请求已发送，请稍候...");
}
// 向群聊列表添加群项（核心函数）
void ChatClient::addGroupItem(const QString &groupId, const QString &groupName)
{
    // 1. 空值校验（避免无效数据）
    if (groupId.isEmpty()) {
        qWarning() << "添加群项失败：群ID不能为空";
        return;
    }

    // 2. 重复添加校验（避免列表中出现重复群）
    for (int i = 0; i < m_lwGroups->count(); ++i) {
        QListWidgetItem *existItem = m_lwGroups->item(i);
        QString existGroupId = existItem->data(Qt::UserRole).toString();
        if (existGroupId == groupId) {
            qInfo() << "群项已存在，无需重复添加：" << groupId;
            return;
        }
    }

    // 3. 群名兜底（避免空群名显示）
    QString safeGroupName = groupName.isEmpty()
                                ? QString("未命名群<%1>").arg(groupId)
                                : groupName;

    // 优化后的富文本渲染（核心修复）
    QString itemText = QString("群ID:%1 群名:%2").arg(groupId).arg(safeGroupName);

    // 5. 创建并添加列表项
    QListWidgetItem *item = new QListWidgetItem(m_lwGroups);
    item->setText(itemText);
    item->setData(Qt::UserRole, groupId);          // 存储群ID（核心，发消息用）
    item->setData(Qt::UserRole + 1, safeGroupName); // 存储群名（备用）
    item->setToolTip(QString("群ID：%1\n群名：%2").arg(groupId).arg(safeGroupName)); // 鼠标悬浮提示
    m_lwGroups->addItem(item);

    qInfo() << "成功添加群项：" << groupId << " - " << safeGroupName;
}
// 处理创建群聊响应
void ChatClient::handleGroupCreateReply(const QStringList &parts)
{
    // 校验参数完整性（success|群ID|群名 / failed|错误信息）
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的创建群聊响应格式错误！");
        return;
    }

    QString status = parts[1];
    if (status == "failed") {
        QString errMsg = parts[2];
        QMessageBox::critical(this, "创建失败", QString("群聊创建失败：%1").arg(errMsg));
        return;
    }

    if (status == "success") {
        if (parts.size() < 4) {
            QMessageBox::warning(this, "响应异常", "缺少群ID/群名信息！");
            return;
        }
        QString groupId = parts[2];
        QString groupName = parts[3];

        // 1. 弹窗提示创建成功
        QMessageBox::information(this, "创建成功", QString("群聊「%1」创建成功！\n群ID：%2").arg(groupName).arg(groupId));

        // 2. 自动将新群添加到群列表
        addGroupItem(groupId, groupName);
    }
}
// 添加群成员
void ChatClient::onAddGroupMemberClicked()
{
    QString groupId = getSelectedGroupId();
    QString groupName = getSelectedGroupName();
    // 1. 校验客户端连接状态
    if (m_tcpSocket->state() != QTcpSocket::ConnectedState) {
        QMessageBox::warning(this, "错误", "未连接到服务器，请先连接！");
        return;
    }

    // 2. 校验用户是否已登录
    if (m_username.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先登录后再操作！");
        return;
    }

    // 3. 校验是否选中群聊
    QListWidgetItem *item = m_lwGroups->currentItem();
    if (!item) {
        QMessageBox::warning(this, "错误", "请选择要操作的群聊！");
        return;
    }

    if (groupId.isEmpty()) {
        QMessageBox::warning(this, "错误", "选中的群聊信息异常，无法获取群ID！");
        return;
    }

    // 5. 获取要添加的成员用户名
    bool isOk = false;
    QString member = QInputDialog::getText(this,
                                           "添加群成员",
                                           "输入成员用户名：",
                                           QLineEdit::Normal,
                                           "",
                                           &isOk);
    // 校验用户是否取消输入
    if (!isOk || member.isEmpty()) {
        if (!isOk) {
            // 取消输入不弹警告，提升体验
            return;
        }
        QMessageBox::warning(this, "错误", "成员用户名不能为空！");
        return;
    }

    // 6. 构造正确的指令（匹配服务端：group_add_member|群ID|操作者|被添加人|群名）
    // 指令格式：cmd|groupId|operatorUser|member|groupName
    QString cmd = QString("group_add|%1|%2|%3|%4")
                      .arg(groupId)
                      .arg(m_username)
                      .arg(member)
                      .arg(groupName.isEmpty() ? "未命名群聊" : groupName);

    // 7. 发送指令并给出反馈
    sendData(cmd.toUtf8());
    //QMessageBox::information(this, "提示", "添加请求已发送，请等待服务器处理！");
}

// 选择好友聊天
void ChatClient::onFriendItemClicked(QListWidgetItem *item)
{
    m_lwFriends->setCurrentItem(item);
    m_lastMsgAnchor = MessageAnchor{};
    m_displayedImageMsgIds.clear();
    m_displayedMessageLineMap.clear();
    m_displayedImageBlockMap.clear();
    m_recentRecallableMessages.clear();
    m_pendingRecallMap.clear();
    m_currentChatUser = item->text();
    m_isGroupChat = false;
    m_teChatLog->clear();
    m_teChatLog->append(QString("【当前聊天对象：%1】").arg(m_currentChatUser));
    updateChatHeader();
}

// 选择群聊
void ChatClient::onGroupItemClicked(QListWidgetItem *item)
{
    m_lwGroups->setCurrentItem(item);
    m_lastMsgAnchor = MessageAnchor{};
    m_displayedImageMsgIds.clear();
    m_displayedMessageLineMap.clear();
    m_displayedImageBlockMap.clear();
    m_recentRecallableMessages.clear();
    m_pendingRecallMap.clear();
    m_currentChatUser = item->text();
    m_isGroupChat = true;
    m_teChatLog->clear();
    m_teChatLog->append(QString("【当前群聊：%1】").arg(m_currentChatUser));
    updateChatHeader();
}

// 发送文本消息
void ChatClient::onSendMsgClicked()
{
    if (m_currentChatUser.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择聊天对象！");
        return;
    }

    QString content = m_leInputMsg->text().trimmed();
    if (content.isEmpty()) {
        QMessageBox::warning(this, "错误", "消息内容不能为空！");
        return;
    }

    // 保存待发送的消息内容，等待服务器确认后再显示
    m_pendingMsgContent = content;
    m_pendingMsgType = "private";

    QString cmd = QString("text_msg|%1|%2|%3|private").arg(m_username).arg(m_currentChatUser).arg(content);
    m_lastChatType = "private"; // 标记为私聊消息
    sendData(cmd.toUtf8());

    // 清空输入框，但不立即显示消息，等待服务器确认
    m_leInputMsg->clear();
}

// 发送图片
void ChatClient::onSendImgClicked()
{
    if (m_currentChatUser.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择聊天对象！");
        return;
    }

    m_imgFilePath = QFileDialog::getOpenFileName(this, "选择图片", "", "图片 (*.jpg *.png *.jpeg)");
    if (m_imgFilePath.isEmpty()) return;

    QFile imgFile(m_imgFilePath);
    if (!imgFile.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "错误", "无法打开图片文件！");
        return;
    }
    m_imgFileSize = imgFile.size();
    imgFile.close();

    m_imgMsgId = QUuid::createUuid().toString().remove("{").remove("}").remove("-");
    QFileInfo fileInfo(m_imgFilePath);
    QString fileName = fileInfo.fileName();

    QString cmd;
    if (m_isGroupChat) {
        QString groupId=getSelectedGroupId();
        if (groupId.isEmpty()) {
            QMessageBox::warning(this, "错误", "群ID为空！");
            return;
        }
        cmd = QString("img_req|%1||%2|%3|%4|%5").arg(m_username).arg(groupId).arg(fileName).arg(m_imgFileSize).arg(m_imgMsgId);
    } else {
        cmd = QString("img_req|%1|%2||%3|%4|%5").arg(m_username).arg(m_currentChatUser).arg(fileName).arg(m_imgFileSize).arg(m_imgMsgId);
    }
    sendData(cmd.toUtf8());

    m_teChatLog->append(QString("[%1] 【图片】图片发送中...").arg(QDateTime::currentDateTime().toString("HH:mm:ss")));
}

// 发送图片分片
void ChatClient::onSendImgSlice(int idx)
{
    QFile imgFile(m_imgFilePath);
    if (!imgFile.open(QIODevice::ReadOnly)) return;

    imgFile.seek(static_cast<qint64>(idx) * 4096);
    QByteArray sliceData = imgFile.read(4096);
    imgFile.close();

    QString cmdHead = QString("img_slice|%1|%2").arg(m_imgMsgId).arg(idx);
    QByteArray sendBuffer;
    sendBuffer.append(cmdHead.toUtf8());
    sendBuffer.append('\n');
    sendBuffer.append(sliceData);

    sendData(sendBuffer);
    if (idx == m_imgTotalSlice - 1) {
        const QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");
        m_teChatLog->append(QString("[%1] 【图片】发送完成").arg(timeStr));
        registerRecallableMessage(m_imgMsgId,
                                  QStringLiteral("[图片] %1").arg(QFileInfo(m_imgFilePath).fileName()),
                                  m_isGroupChat,
                                  m_isGroupChat ? getSelectedGroupId() : QString());

        // 分片全部发送后，直接在当前会话显示本地图片预览
        if (m_isGroupChat) {
            displayImageMessage(QStringLiteral("我"), m_imgFilePath, true, getSelectedGroupId(), m_imgMsgId);
        } else {
            displayImageMessage(QStringLiteral("我"), m_imgFilePath, false, QString(), m_imgMsgId);
        }
        m_displayedImageMsgIds.insert(m_imgMsgId);
    }
}

// 撤回消息
void ChatClient::onRecallMsgClicked()
{
    if (m_currentChatUser.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("错误"), QStringLiteral("请先选择会话"));
        return;
    }

    QList<RecallableMessage> candidates;
    QStringList candidateTexts;
    for (auto it = m_recentRecallableMessages.crbegin(); it != m_recentRecallableMessages.crend(); ++it) {
        const RecallableMessage &item = *it;
        if (item.recalled) {
            continue;
        }
        if (m_isGroupChat) {
            const QString currentGroupId = getSelectedGroupId();
            if (!item.isGroup || item.groupId != currentGroupId) {
                continue;
            }
        } else {
            if (item.isGroup) {
                continue;
            }
        }
        candidates.append(item);
        candidateTexts.append(QStringLiteral("%1 | %2")
                                  .arg(item.createdAt.toString(QStringLiteral("HH:mm:ss")))
                                  .arg(item.preview));
    }

    if (candidates.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("撤回"), QStringLiteral("当前会话暂无可撤回的消息"));
        return;
    }

    bool ok = false;
    const QString selected = QInputDialog::getItem(this,
                                                   QStringLiteral("选择要撤回的消息"),
                                                   QStringLiteral("请选择消息："),
                                                   candidateTexts,
                                                   0,
                                                   false,
                                                   &ok);
    if (!ok || selected.isEmpty()) {
        return;
    }
    const int selectedIndex = candidateTexts.indexOf(selected);
    if (selectedIndex < 0 || selectedIndex >= candidates.size()) {
        return;
    }
    const RecallableMessage selectedMsg = candidates[selectedIndex];
    const QString requestId = QUuid::createUuid().toString(QUuid::WithoutBraces);
    const QString chatType = selectedMsg.isGroup ? QStringLiteral("group") : QStringLiteral("private");
    const QString targetId = selectedMsg.isGroup ? selectedMsg.groupId : m_currentChatUser;
    QString cmd = QString("msg_recall|%1|%2|%3|%4|%5")
                      .arg(requestId)
                      .arg(selectedMsg.msgId)
                      .arg(m_username)
                      .arg(chatType)
                      .arg(targetId);

    PendingRecall pending;
    pending.requestId = requestId;
    pending.msgId = selectedMsg.msgId;
    pending.isGroup = selectedMsg.isGroup;
    pending.groupId = selectedMsg.groupId;
    pending.preview = selectedMsg.preview;
    m_pendingRecallMap.insert(requestId, pending);
    sendData(cmd.toUtf8());

    m_teChatLog->append(QString("[%1] 【系统】撤回中... %2")
                            .arg(QDateTime::currentDateTime().toString("HH:mm:ss"))
                            .arg(selectedMsg.preview));
}

// 获取设备ID
// ChatClient.cpp：获取设备ID（原有函数优化）
QString ChatClient::getDeviceId()
{
    QSettings settings("QtChat", "ChatClient");
    QString devId = settings.value("device_id").toString();
    if (devId.isEmpty()) {
        // 生成UUID并持久化到本地配置文件
        devId = QUuid::createUuid().toString().remove("{").remove("}").remove("-");
        settings.setValue("device_id", devId);
        //settings.sync(); // 强制写入磁盘
    }
    return devId;
}

void ChatClient::onForwardMsgClicked()
{
    if (m_lastMsgAnchor.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("转发"),
                                 QStringLiteral("当前会话内暂无可转发的消息。"));
        return;
    }
    if (!m_tcpSocket || m_tcpSocket->state() != QTcpSocket::ConnectedState) {
        QMessageBox::warning(this, QStringLiteral("错误"), QStringLiteral("未连接到服务器"));
        return;
    }
    if (m_username.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("错误"), QStringLiteral("请先登录"));
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle(QStringLiteral("转发到…"));
    dlg.resize(380, 360);
    auto *lay = new QVBoxLayout(&dlg);
    auto *lw = new QListWidget(&dlg);
    for (int i = 0; i < m_lwFriends->count(); ++i) {
        const QString name = m_lwFriends->item(i)->text();
        auto *it = new QListWidgetItem(QStringLiteral("好友：%1").arg(name));
        it->setData(Qt::UserRole, QStringLiteral("f|%1").arg(name));
        lw->addItem(it);
    }
    for (int i = 0; i < m_lwGroups->count(); ++i) {
        QListWidgetItem *gi = m_lwGroups->item(i);
        const QString gid = gi->data(Qt::UserRole).toString();
        const QString gname = gi->data(Qt::UserRole + 1).toString();
        auto *it = new QListWidgetItem(QStringLiteral("群聊：%1").arg(gname));
        it->setData(Qt::UserRole, QStringLiteral("g|%1").arg(gid));
        lw->addItem(it);
    }
    lay->addWidget(lw);
    auto *btnRow = new QHBoxLayout();
    auto *btnOk = new QPushButton(QStringLiteral("转发"), &dlg);
    auto *btnCancel = new QPushButton(QStringLiteral("取消"), &dlg);
    btnRow->addStretch();
    btnRow->addWidget(btnOk);
    btnRow->addWidget(btnCancel);
    lay->addLayout(btnRow);

    connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    connect(btnOk, &QPushButton::clicked, &dlg, [&dlg, lw]() {
        if (!lw->currentItem()) {
            QMessageBox::warning(&dlg, QStringLiteral("转发"), QStringLiteral("请选择好友或群聊"));
            return;
        }
        dlg.accept();
    });
    connect(lw, &QListWidget::itemDoubleClicked, &dlg, &QDialog::accept);

    if (dlg.exec() != QDialog::Accepted || !lw->currentItem())
        return;

    const QString tag = lw->currentItem()->data(Qt::UserRole).toString();
    const int sep = tag.indexOf(QLatin1Char('|'));
    if (sep <= 0 || sep >= tag.size() - 1) {
        QMessageBox::warning(this, QStringLiteral("转发"), QStringLiteral("目标数据无效"));
        return;
    }
    const QString kind = tag.left(sep);
    const QString targetPayload = tag.mid(sep + 1);

    const QString preview = m_lastMsgAnchor.preview.isEmpty()
                                ? QStringLiteral("(无预览)")
                                : m_lastMsgAnchor.preview;
    const QString text = QStringLiteral("[转发 %1] %2").arg(m_lastMsgAnchor.sender).arg(preview);

    if (kind == QLatin1String("f")) {
        const QString to = targetPayload;
        if (to == m_username) {
            QMessageBox::warning(this, QStringLiteral("转发"), QStringLiteral("不能转发给自己"));
            return;
        }
        sendData(QStringLiteral("text_msg|%1|%2|%3|private").arg(m_username, to, text).toUtf8());
        QMessageBox::information(this, QStringLiteral("转发"), QStringLiteral("已发送转发给好友 %1").arg(to));
    } else if (kind == QLatin1String("g")) {
        const QString gid = targetPayload;
        if (gid.isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("转发"), QStringLiteral("群ID无效"));
            return;
        }
        sendData(QStringLiteral("group_msg|%1|%2|%3|group").arg(m_username, gid, text).toUtf8());
        QMessageBox::information(this, QStringLiteral("转发"), QStringLiteral("已发送转发到群聊"));
    }
}

void ChatClient::requestImageFetch(const QString &msgId, const QString &serverPath)
{
    if (msgId.isEmpty() || serverPath.trimmed().isEmpty()) {
        return;
    }
    QString cmd = QString("img_fetch|%1|%2|%3").arg(msgId, m_username, serverPath);
    sendData(cmd.toUtf8());
}

void ChatClient::handleImageDataBegin(const QStringList &parts)
{
    if (parts.size() < 6) {
        return;
    }

    const QString status = parts[1];
    const QString msgId = parts[2];
    if (status != "success") {
        const QString err = parts[5];
        m_teChatLog->append(QString("  [图片下载失败: %1]").arg(err));
        m_pendingImageInfoMap.remove(msgId);
        m_imageDownloadMap.remove(msgId);
        return;
    }

    ImageDownloadCtx ctx;
    ctx.msgId = msgId;
    ctx.fileName = parts[3];
    ctx.fileSize = parts[4].toLongLong();
    ctx.totalSlice = parts[5].toInt();
    m_imageDownloadMap.insert(msgId, ctx);
}

void ChatClient::handleImageDataSlice(const QByteArray &realData)
{
    const int splitIdx = realData.indexOf('\n');
    if (splitIdx < 0) {
        return;
    }

    const QString header = QString::fromUtf8(realData.left(splitIdx));
    const QStringList parts = header.split('|');
    if (parts.size() < 3) {
        return;
    }

    const QString msgId = parts[1];
    const int sliceIdx = parts[2].toInt();
    if (!m_imageDownloadMap.contains(msgId)) {
        return;
    }

    ImageDownloadCtx &ctx = m_imageDownloadMap[msgId];
    ctx.sliceMap.insert(sliceIdx, realData.mid(splitIdx + 1));
}

void ChatClient::handleImageDataEnd(const QStringList &parts)
{
    if (parts.size() < 2) {
        return;
    }

    const QString msgId = parts[1];
    if (!m_imageDownloadMap.contains(msgId) || !m_pendingImageInfoMap.contains(msgId)) {
        return;
    }

    ImageDownloadCtx ctx = m_imageDownloadMap.value(msgId);
    PendingImageInfo info = m_pendingImageInfoMap.value(msgId);
    if (ctx.totalSlice <= 0 || ctx.sliceMap.size() < ctx.totalSlice) {
        m_teChatLog->append(QString("  [图片下载不完整: %1]").arg(msgId));
        m_imageDownloadMap.remove(msgId);
        m_pendingImageInfoMap.remove(msgId);
        return;
    }

    QString cacheRoot = ClientConfig::instance()->imgCachePath();
    if (QDir::isRelativePath(cacheRoot)) {
        cacheRoot = QDir(QCoreApplication::applicationDirPath()).absoluteFilePath(cacheRoot);
    }

    QDir cacheDir(cacheRoot);
    if (!cacheDir.exists()) {
        cacheDir.mkpath(".");
    }

    QString fileName = ctx.fileName;
    if (fileName.isEmpty()) {
        fileName = QString("%1.jpg").arg(msgId);
    }
    const QString localPath = cacheDir.absoluteFilePath(fileName);
    QFile outFile(localPath);
    if (!outFile.open(QIODevice::WriteOnly)) {
        m_teChatLog->append(QString("  [图片保存失败: %1]").arg(localPath));
        m_imageDownloadMap.remove(msgId);
        m_pendingImageInfoMap.remove(msgId);
        return;
    }

    for (int i = 0; i < ctx.totalSlice; ++i) {
        if (!ctx.sliceMap.contains(i)) {
            outFile.close();
            m_teChatLog->append(QString("  [图片分片缺失: %1/%2]").arg(i + 1).arg(ctx.totalSlice));
            m_imageDownloadMap.remove(msgId);
            m_pendingImageInfoMap.remove(msgId);
            return;
        }
        outFile.write(ctx.sliceMap.value(i));
    }
    outFile.close();

    m_imageDownloadMap.remove(msgId);
    m_pendingImageInfoMap.remove(msgId);
    displayImageMessage(info.from, localPath, info.isGroup, info.groupId, msgId);
}

// 群消息发送按钮点击事件
// 1. 发送群消息时获取选中的群ID
void ChatClient::onGroupMsgClicked()
{
    QString groupId = getSelectedGroupId();
    if (groupId.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择要发送消息的群聊！");
        return;
    }

    QString content = m_leInputMsg->text().trimmed();
    if (content.isEmpty()) {
        QMessageBox::warning(this, "错误", "消息内容不能为空！");
        return;
    }
    // 构造指令并发送（复用之前的逻辑）
    QString cmd = QString("group_msg|%1|%2|%3|group")
                      .arg(m_username)
                      .arg(groupId)
                      .arg(content);
    m_lastChatType="group";
    sendData(cmd.toUtf8());
    m_leInputMsg->clear();
}
void ChatClient::handleGroupMsgReply(const QStringList &parts)
{
    // 校验响应参数完整性
    if (parts.size() < 3) {
        QMessageBox::warning(this, "提示", "服务器响应格式错误：群消息响应参数不全");
        return;
    }

    QString status = parts[1];    // success/failed
    QString msg = parts[2];       // 响应描述

    // 成功响应：友好提示（可选，也可仅日志）
    if (status == "success") {
        qInfo() << "群消息发送成功：" << msg;
    }
    // 失败响应：必须弹窗提示，告知用户具体原因
    else if (status == "failed") {
        QMessageBox::critical(this, "发送失败", QString("群消息发送失败：%1").arg(msg));
    }
}

void ChatClient::handleGroupAddReply(const QStringList &parts)
{
    // 校验参数完整性
    if (parts.size() < 3) {
        QMessageBox::warning(this, "提示", "服务器响应格式错误：添加群成员响应参数不全");
        return;
    }

    QString status = parts[1];    // success/failed
    QString msg = parts[2];       // 响应描述

    // 成功响应：友好提示
    if (status == "success") {
        QMessageBox::information(this, "添加成功", msg);
    }
    // 失败响应：错误提示
    else if (status == "failed") {
        QMessageBox::critical(this, "添加失败", msg);
    }
}

void ChatClient::handleGroupAddNotify(const QStringList &parts)
{
    // 校验参数完整性（群ID|群名|添加人）
    if (parts.size() < 4) {
        qWarning() << "group_add_notify 参数错误：" << parts;
        return;
    }

    QString groupId = parts[1];    // 群ID
    QString groupName = parts[2];  // 群名
    QString operatorUser = parts[3]; // 添加人

    // 1. 弹窗通知用户被添加到群
    int ret = QMessageBox::information(this,
                                       "群通知",
                                       QString("你被 <%1> 添加到群聊：%2（群ID：%3）\n是否立即刷新群列表？")
                                           .arg(operatorUser)
                                           .arg(groupName)
                                           .arg(groupId),
                                       QMessageBox::Yes | QMessageBox::No,
                                       QMessageBox::Yes);

    // 2. 用户确认后刷新群列表（自动添加新群）
    if (ret == QMessageBox::Yes) {
        // 方式1：直接添加该群到列表
        addGroupItem(groupId, groupName);
    }
    // 可选：记录日志
    qInfo() << "被添加到群：" << groupName << "（ID：" << groupId << "），添加人：" << operatorUser;
}
// 刷新群列表按钮点击事件（核心实现）
void ChatClient::onRefreshGroupListClicked()
{

    // 2. 调用核心函数请求群列表
    requestMyGroups();
}
// ChatClient.cpp
void ChatClient::requestMyGroups()
{
    // 1. 前置校验：是否连接服务器
    if (m_tcpSocket->state() != QTcpSocket::ConnectedState) {
        QMessageBox::warning(this, "操作失败", "未连接到服务器，请先连接！");
        return;
    }

    // 2. 前置校验：是否已登录
    if (m_username.isEmpty()) {
        QMessageBox::warning(this, "操作失败", "请先登录后再获取群列表！");
        return;
    }

    // 3. 构造请求指令：get_my_groups|用户名
    QString cmd = QString("get_my_groups|%1").arg(m_username);

    // 4. 发送请求（复用粘包处理的sendData）
    sendData(cmd.toUtf8());
}
void ChatClient::clearGroupList()
{
    // 1. 清空列表控件
    m_lwGroups->clear();

    // 2. 重置关联状态（避免空指针/无效状态）
   // m_currentChatGroupId.clear();

    qInfo() << "群聊列表已清空";
}

// 处理服务端返回的群列表响应（my_groups_reply）
void ChatClient::handleMyGroupsReply(const QStringList &parts)
{
    // 2. 校验响应参数完整性（至少要有 cmd|status|data）
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的群列表格式错误：参数不完整！");
        return;
    }

    QString status = parts[1].trimmed();
    // 核心修复：把 parts[2] 到末尾的所有元素用 | 拼接回原始 groupData
    QString responseData = parts.mid(2).join('|');

    // 3. 处理失败场景
    if (status == "failed") {
        QMessageBox::critical(this, "操作失败", QString("获取群列表失败：%1").arg(responseData));
        return;
    }

    // 4. 处理成功场景
    if (status == "success") {
        clearGroupList();
        if (responseData.isEmpty()) {
            QMessageBox::information(this, "提示", "你暂无所属群聊！");
            return;
        }

        // 解析群列表数据（格式：群ID|群名,群ID|群名）
        QStringList groupPairs = responseData.split(',');
        int validGroupCount = 0;

        for (const QString &pair : groupPairs) {
            QStringList groupInfo = pair.split('|');
            // 仅过滤：字段数≠2 或 群ID为空 的项（保留纯数字群名）
            if (groupInfo.size() != 2 || groupInfo[0].isEmpty()) {
                qWarning() << "过滤无效群信息：" << pair;
                continue;
            }

            QString groupId = groupInfo[0].trimmed();
            QString groupName = groupInfo[1].trimmed();
            if (groupName.isEmpty()) {
                groupName = QString("未命名群<%1>").arg(groupId);
            }

            addGroupItem(groupId, groupName);
            validGroupCount++;
        }

        QMessageBox::information(this, "操作成功", QString("成功获取群列表，共 %1 个群聊！").arg(validGroupCount));
        if (validGroupCount > 0) {
            m_lwGroups->setCurrentItem(m_lwGroups->item(0));
        }
    }
}

QString ChatClient::getSelectedGroupId()
{
    // 1. 校验是否选中项
    QListWidgetItem *selectedItem = m_lwGroups->currentItem();
    if (!selectedItem) {
        qWarning() << "未选中任何群聊";
        return "";
    }

    // 2. 获取并返回群ID
    QString groupId = selectedItem->data(Qt::UserRole).toString();
    if (groupId.isEmpty()) {
        qWarning() << "选中的群项无有效群ID";
        return "";
    }
    // 3. 更新当前选中的群ID（可选，便于后续使用）
    //m_currentChatGroupId = groupId;

    return groupId;
}
// 补充：获取选中的群名（辅助函数，提升易用性）
QString ChatClient::getSelectedGroupName()
{
    QListWidgetItem *selectedItem = m_lwGroups->currentItem();
    if (!selectedItem) return "";

    QString groupName = selectedItem->data(Qt::UserRole + 1).toString();
    return groupName.isEmpty() ? QString("未命名群<%1>").arg(getSelectedGroupId()) : groupName;
}

// ==================== 心跳机制 ====================
void ChatClient::sendHeartbeat()
{
    if (m_tcpSocket->state() == QTcpSocket::ConnectedState) {
        sendData("ping");
    }
}

// ==================== 好友申请处理 ====================
void ChatClient::onFriendApplyListClicked()
{
    if (m_username.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先登录！");
        return;
    }

    QString cmd = QString("friend_apply_list|%1").arg(m_username);
    sendData(cmd.toUtf8());
}

void ChatClient::handleFriendApplyListReply(const QStringList &parts)
{
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的好友申请列表格式错误！");
        return;
    }

    QString status = parts[1];
    if (status == "failed") {
        QMessageBox::critical(this, "操作失败", parts[2]);
        return;
    }

    if (status == "success") {
        m_friendApplyList.clear();
        QStringList applicants = parts[2].split(",");

        for (const QString &applicant : applicants) {
            if (!applicant.isEmpty()) {
                m_friendApplyList.append(applicant);
            }
        }

        if (m_friendApplyList.isEmpty()) {
            QMessageBox::information(this, "好友申请", "暂没有待处理的好友申请！");
            return;
        }

        // 显示好友申请列表对话框
        QStringList items;
        for (int i = 0; i < m_friendApplyList.size(); ++i) {
            items.append(QString("%1. %2").arg(i + 1).arg(m_friendApplyList[i]));
        }

        bool ok;
        QString item = QInputDialog::getItem(this, "好友申请列表",
                                             "请选择要处理的申请（输入序号或用户名）：",
                                             items, 0, false, &ok);
        if (ok && !item.isEmpty()) {
            // 提取用户名
            QString selectedUser = item.mid(item.indexOf(". ") + 2);

            // 询问同意还是拒绝
            QMessageBox::StandardButton reply;
            reply = QMessageBox::question(this, "处理好友申请",
                                          QString("是否同意 %1 的好友申请？").arg(selectedUser),
                                          QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

            if (reply == QMessageBox::Yes) {
                QString cmd = QString("friend_accept|%1|%2").arg(m_username).arg(selectedUser);
                sendData(cmd.toUtf8());
            } else if (reply == QMessageBox::No) {
                QString cmd = QString("friend_reject|%1|%2").arg(m_username).arg(selectedUser);
                sendData(cmd.toUtf8());
            }
        }
    }
}

void ChatClient::onFriendAcceptClicked()
{
    // 此功能已集成到handleFriendApplyListReply中
}

void ChatClient::onFriendRejectClicked()
{
    // 此功能已集成到handleFriendApplyListReply中
}

void ChatClient::handleFriendAcceptReply(const QStringList &parts)
{
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的响应格式错误！");
        return;
    }

    QString status = parts[1];
    QString msg = parts[2];

    if (status == "success") {
        QMessageBox::information(this, "操作成功", msg);
        // 刷新好友列表
        onRefreshFriendListClicked();
    } else {
        QMessageBox::critical(this, "操作失败", msg);
    }
}

void ChatClient::handleFriendRejectReply(const QStringList &parts)
{
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的响应格式错误！");
        return;
    }

    QString status = parts[1];
    QString msg = parts[2];

    if (status == "success") {
        QMessageBox::information(this, "操作成功", msg);
    } else {
        QMessageBox::critical(this, "操作失败", msg);
    }
}

void ChatClient::handleFriendAcceptNotify(const QStringList &parts)
{
    if (parts.size() < 3) return;

    QString accepter = parts[1];
    QString applicant = parts[2];

    if (applicant == m_username) {
        QMessageBox::information(this, "好友通知",
                                 QString("%1 已同意你的好友申请！").arg(accepter));
        // 刷新好友列表
        onRefreshFriendListClicked();
    }
}

void ChatClient::handleFriendRejectNotify(const QStringList &parts)
{
    if (parts.size() < 3) return;

    QString rejecter = parts[1];
    QString applicant = parts[2];

    if (applicant == m_username) {
        QMessageBox::information(this, "好友通知",
                                 QString("%1 拒绝了你的好友申请！").arg(rejecter));
    }
}

// ==================== 历史消息查询 ====================
void ChatClient::onHistoryMsgClicked()
{
    if (m_username.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先登录！");
        return;
    }

    if (m_currentChatUser.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择聊天对象！");
        return;
    }

    // 查询历史消息，默认第1页，每页20条
    QString chatType = m_isGroupChat ? "group" : "private";
    QString target = m_isGroupChat ? getSelectedGroupId() : m_currentChatUser;

    if (target.isEmpty()) {
        QMessageBox::warning(this, "错误", "无法获取聊天对象ID！");
        return;
    }

    QString cmd = QString("history_msg|%1|%2|%3|1|20").arg(m_username).arg(chatType).arg(target);
    sendData(cmd.toUtf8());
}

void ChatClient::handleHistoryMsgReply(const QStringList &parts)
{
    if (parts.size() < 6) {
        QMessageBox::warning(this, "响应异常", "服务器返回的历史消息格式错误！");
        return;
    }

    QString status = parts[1];
    if (status == "failed") {
        // 拼接错误信息
        QString errorMsg = parts.mid(2).join("|");
        QMessageBox::critical(this, "查询失败", errorMsg);
        return;
    }

    if (status == "success") {
        int page = parts[2].toInt();
        int totalPages = parts[3].toInt();
        int totalCount = parts[4].toInt();
        QString msgData = parts.mid(5).join("|");

        if (msgData.isEmpty()) {
            QMessageBox::information(this, "历史消息", "暂无历史消息！");
            return;
        }

        // 显示历史消息对话框
        QDialog *historyDialog = new QDialog(this);
        historyDialog->setWindowTitle(QString("历史消息 - 第%1/%2页 (共%3条)").arg(page).arg(totalPages).arg(totalCount));
        historyDialog->resize(600, 400);

        QVBoxLayout *layout = new QVBoxLayout(historyDialog);
        QTextEdit *teHistory = new QTextEdit(historyDialog);
        teHistory->setReadOnly(true);

        // 解析消息列表
        QStringList messages = msgData.split(";");
        for (const QString &msg : messages) {
            QStringList msgParts = msg.split("|");
            if (msgParts.size() >= 6) {
                QString msgId = msgParts[0];
                QString sender = msgParts[1];
                QString msgSubtype = msgParts[2];
                QString content = msgParts[3];
                QString filePath = msgParts[4];
                QString status = "normal";
                QString sendTime;
                if (msgParts.size() >= 7) {
                    status = msgParts[5];
                    sendTime = msgParts[6];
                } else {
                    sendTime = msgParts[5];
                }

                // 还原转义字符
                content.replace("\\|", "|");
                filePath.replace("\\|", "|");

                QString displayMsg;
                if (status == "recall") {
                    displayMsg = QString("[%1] %2: [消息已撤回]").arg(sendTime).arg(sender);
                    teHistory->append(displayMsg);
                    continue;
                }
                if (msgSubtype == "text") {
                    displayMsg = QString("[%1] %2: %3 %4")
                                     .arg(sendTime)
                                     .arg(sender)
                                     .arg(content)
                                     .arg(status == "recall" ? "(已撤回)" : "");
                } else if (msgSubtype == "img") {
                    displayMsg = QString("[%1] %2: [图片] %3 %4")
                                     .arg(sendTime)
                                     .arg(sender)
                                     .arg(filePath)
                                     .arg(status == "recall" ? "(已撤回)" : "");
                }

                teHistory->append(displayMsg);
            }
        }

        layout->addWidget(teHistory);

        QHBoxLayout *btnLayout = new QHBoxLayout();
        QPushButton *btnPrev = new QPushButton("上一页", historyDialog);
        QPushButton *btnNext = new QPushButton("下一页", historyDialog);
        QPushButton *btnClose = new QPushButton("关闭", historyDialog);

        btnPrev->setEnabled(page > 1);
        btnNext->setEnabled(page < totalPages);

        btnLayout->addWidget(btnPrev);
        btnLayout->addWidget(btnNext);
        btnLayout->addStretch();
        btnLayout->addWidget(btnClose);

        layout->addLayout(btnLayout);

        connect(btnClose, &QPushButton::clicked, historyDialog, &QDialog::accept);

        historyDialog->exec();
        delete historyDialog;
    }
}

// ==================== 群成员管理 ====================
void ChatClient::onGroupMembersClicked()
{
    QString groupId = getSelectedGroupId();
    if (groupId.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择要查看的群聊！");
        return;
    }

    QString cmd = QString("group_members|%1").arg(groupId);
    sendData(cmd.toUtf8());
}

void ChatClient::handleGroupMembersReply(const QStringList &parts)
{
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的群成员列表格式错误！");
        return;
    }

    QString status = parts[1];
    if (status == "failed") {
        QString errorMsg = parts.mid(2).join("|");
        QMessageBox::critical(this, "查询失败", errorMsg);
        return;
    }

    if (status == "success") {
        QString memberData = parts.mid(2).join("|");

        if (memberData.isEmpty()) {
            QMessageBox::information(this, "群成员", "该群暂无成员！");
            return;
        }

        // 解析成员列表
        QStringList members = memberData.split(",");
        QStringList displayList;

        for (const QString &member : members) {
            QStringList memberInfo = member.split("|");
            if (memberInfo.size() >= 2) {
                QString username = memberInfo[0];
                QString role = memberInfo[1];
                QString roleDisplay;
                if (role == "owner") roleDisplay = "群主";
                else if (role == "admin") roleDisplay = "管理员";
                else roleDisplay = "成员";

                displayList.append(QString("%1 (%2)").arg(username).arg(roleDisplay));
            }
        }

        QMessageBox::information(this, "群成员列表", displayList.join("\n"));
    }
}

void ChatClient::onGroupRemoveMemberClicked()
{
    QString groupId = getSelectedGroupId();
    if (groupId.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择要操作的群聊！");
        return;
    }

    bool ok;
    QString member = QInputDialog::getText(this, "删除群成员",
                                           "请输入要删除的成员用户名：",
                                           QLineEdit::Normal, "", &ok);
    if (!ok || member.isEmpty()) {
        return;
    }

    QString cmd = QString("group_remove|%1|%2|%3").arg(groupId).arg(m_username).arg(member);
    sendData(cmd.toUtf8());
}

void ChatClient::handleGroupRemoveReply(const QStringList &parts)
{
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的响应格式错误！");
        return;
    }

    QString status = parts[1];
    QString msg = parts[2];

    if (status == "success") {
        QMessageBox::information(this, "操作成功", msg);
    } else {
        QMessageBox::critical(this, "操作失败", msg);
    }
}

void ChatClient::handleGroupRemoveNotify(const QStringList &parts)
{
    if (parts.size() < 4) return;

    QString groupId = parts[1];
    QString member = parts[2];
    QString operatorUser = parts[3];

    if (member == m_username) {
        QMessageBox::warning(this, "群通知",
                             QString("你已被 %1 从群<%2>中移除！").arg(operatorUser).arg(groupId));
        // 刷新群列表
        requestMyGroups();
    }
}

void ChatClient::onGroupQuitClicked()
{
    QString groupId = getSelectedGroupId();
    if (groupId.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择要退出的群聊！");
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认退出",
                                  "确定要退出该群聊吗？",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString cmd = QString("group_quit|%1|%2").arg(groupId).arg(m_username);
        sendData(cmd.toUtf8());
    }
}

void ChatClient::handleGroupQuitReply(const QStringList &parts)
{
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的响应格式错误！");
        return;
    }

    QString status = parts[1];
    QString msg = parts[2];

    if (status == "success") {
        QMessageBox::information(this, "操作成功", msg);
        // 刷新群列表
        requestMyGroups();
    } else {
        QMessageBox::critical(this, "操作失败", msg);
    }
}

void ChatClient::onGroupDismissClicked()
{
    QString groupId = getSelectedGroupId();
    if (groupId.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择要解散的群聊！");
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认解散",
                                  "确定要解散该群聊吗？此操作不可恢复！",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        QString cmd = QString("group_dismiss|%1|%2").arg(groupId).arg(m_username);
        sendData(cmd.toUtf8());
    }
}

void ChatClient::handleGroupDismissReply(const QStringList &parts)
{
    if (parts.size() < 3) {
        QMessageBox::warning(this, "响应异常", "服务器返回的响应格式错误！");
        return;
    }

    QString status = parts[1];
    QString msg = parts[2];

    if (status == "success") {
        QMessageBox::information(this, "操作成功", msg);
        // 刷新群列表
        requestMyGroups();
    } else {
        QMessageBox::critical(this, "操作失败", msg);
    }
}

void ChatClient::handleGroupDismissNotify(const QStringList &parts)
{
    if (parts.size() < 3) return;

    QString groupId = parts[1];
    QString operatorUser = parts[2];

    QMessageBox::information(this, "群通知",
                             QString("群<%1>已被 %2 解散！").arg(groupId).arg(operatorUser));
    // 刷新群列表
    requestMyGroups();
}

// ==================== 图片消息显示 ====================
void ChatClient::displayImageMessage(const QString &from, const QString &imgPath, bool isGroup, const QString &groupId, const QString &msgId)
{
    QString timeStr = QDateTime::currentDateTime().toString("HH:mm:ss");

    // 显示发送者信息
    QString headerLine;
    if (isGroup) {
        headerLine = QString("[%1] 群聊<%2> %3：发送了图片").arg(timeStr).arg(groupId).arg(from);
        m_teChatLog->append(headerLine);
    } else {
        headerLine = QString("[%1] %2：发送了图片").arg(timeStr).arg(from);
        m_teChatLog->append(headerLine);
    }

    // 服务端可能返回其本机绝对路径，客户端需按文件名回落到本地共享目录/缓存目录查找
    QString sharedPath = ClientConfig::instance()->imgSharedPath();
    QString cachePath = ClientConfig::instance()->imgCachePath();
    QString normalizedPath = imgPath.trimmed();
    QString fileName = QFileInfo(normalizedPath).fileName();

    qDebug() << "[displayImageMessage] 共享路径:" << sharedPath;
    qDebug() << "[displayImageMessage] 缓存路径:" << cachePath;
    qDebug() << "[displayImageMessage] 原始路径:" << imgPath;
    qDebug() << "[displayImageMessage] 文件名:" << fileName;

    QStringList candidates;
    candidates << normalizedPath;

    if (!fileName.isEmpty()) {
        candidates << QDir(sharedPath).absoluteFilePath(fileName);
        candidates << QDir(cachePath).absoluteFilePath(fileName);
        candidates << QDir(QCoreApplication::applicationDirPath()).absoluteFilePath(QString("chat_img/%1").arg(fileName));
        candidates << QDir(QCoreApplication::applicationDirPath()).absoluteFilePath(QString("chat_img_cache/%1").arg(fileName));
    }

    QString absolutePath;
    QFileInfo fileInfo;
    for (const QString &candidate : candidates) {
        QFileInfo candidateInfo(candidate);
        if (candidateInfo.exists() && candidateInfo.isFile()) {
            absolutePath = candidateInfo.absoluteFilePath();
            fileInfo = candidateInfo;
            break;
        }
    }

    qDebug() << "[displayImageMessage] 候选路径:" << candidates;
    qDebug() << "[displayImageMessage] 最终路径:" << absolutePath;

    if (!fileInfo.exists()) {
        qDebug() << "[displayImageMessage] 文件不存在!";
        m_teChatLog->append(QString("  [图片文件不存在: %1]").arg(normalizedPath));
        if (!fileName.isEmpty()) {
            m_teChatLog->append(QString("  [已尝试共享目录查找: %1]").arg(fileName));
        }
        return;
    }
    qDebug() << "[displayImageMessage] 文件大小:" << fileInfo.size() << "bytes";

    // 加载并显示图片缩略图
    QImage image(absolutePath);
    if (image.isNull()) {
        qDebug() << "[displayImageMessage] QImage加载失败!";
        m_teChatLog->append(QString("  [图片加载失败: %1]").arg(absolutePath));
        return;
    }
    qDebug() << "[displayImageMessage] 图片加载成功, 尺寸:" << image.width() << "x" << image.height();

    // 创建缩略图（最大宽度300像素，最大高度200像素）
    QImage thumbnail = image.scaled(300, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // 将图片转换为HTML格式显示在QTextEdit中
    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    buffer.open(QIODevice::WriteOnly);
    thumbnail.save(&buffer, "PNG");
    QString base64 = QString::fromLatin1(byteArray.toBase64());

    const QString viewHref = QUrl::fromLocalFile(absolutePath).toString(QUrl::FullyEncoded);

    // 插入可点击缩略图：点击即查看原图
    QString imgHtml = QString("<a href=\"%1\"><img src=\"data:image/png;base64,%2\" width=\"%3\" height=\"%4\" /></a>")
                          .arg(viewHref)
                          .arg(base64)
                          .arg(thumbnail.width())
                          .arg(thumbnail.height());
    m_teChatLog->append(imgHtml);
    m_teChatLog->append(""); // 空行
    const QString recalledLineText = isGroup
                                         ? QString("[%1] 群聊<%2> %3：该消息已撤回").arg(timeStr).arg(groupId).arg(from)
                                         : QString("[%1] %2：该消息已撤回").arg(timeStr).arg(from);
    trackDisplayedImageBlock(msgId, headerLine, recalledLineText);
    if (!msgId.isEmpty()) {
        m_displayedImageMsgIds.insert(msgId);
    }
}

void ChatClient::showImageViewer(const QString &imgPath)
{
    QDialog *viewer = new QDialog(this);
    viewer->setWindowTitle("查看图片");
    viewer->resize(800, 600);

    QVBoxLayout *layout = new QVBoxLayout(viewer);

    QLabel *imgLabel = new QLabel(viewer);
    QImage image(imgPath);
    if (!image.isNull()) {
        // 自适应窗口大小
        QImage scaled = image.scaled(780, 580, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        imgLabel->setPixmap(QPixmap::fromImage(scaled));
        imgLabel->setAlignment(Qt::AlignCenter);
    } else {
        imgLabel->setText("图片加载失败");
    }

    layout->addWidget(imgLabel);

    QPushButton *btnClose = new QPushButton("关闭", viewer);
    layout->addWidget(btnClose);

    connect(btnClose, &QPushButton::clicked, viewer, &QDialog::accept);

    viewer->exec();
    delete viewer;
}
