#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include <QWidget>
#include <QTcpSocket>
#include <QLineEdit>
#include <QTextBrowser>
#include <QPushButton>
#include <QListWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFileDialog>
#include <QTimer>
#include <QSettings>
#include <QUuid>
#include <QDateTime>
#include <QMessageBox>
#include<QInputDialog>
#include <QString>
#include <QListWidgetItem>
#include <QImage>
#include <QPixmap>
#include <QBuffer>
#include <QDialog>
#include <QMap>
#include <QSet>

#include "ClientConfig.h"
class ChatClient : public QWidget
{
    Q_OBJECT

public:
    explicit ChatClient(QWidget *parent = nullptr);
    ~ChatClient() override;

private slots:
    // 网络相关
    void onConnected();
    void onDisconnected();
    void onReadyRead();

    // 登录/注册
    void onRegisterClicked();
    void onLoginClicked();
    void onLogoutClicked();

    // 好友管理
    void onFriendApplyClicked();
    void onFriendDeleteClicked();
    void onRefreshFriendListClicked();

    // 消息相关
    void onSendMsgClicked();
    void onSendImgClicked();
    void onSendImgSlice(int idx);
    void onRecallMsgClicked();

    // 群聊相关
    void onCreateGroupClicked();
    void onAddGroupMemberClicked();
    void onGroupMsgClicked();
    void handleGroupCreateReply(const QStringList &parts);
    // 处理添加群成员响应
    void handleGroupAddReply(const QStringList &parts);
    // 处理被添加到群的通知
    void handleGroupAddNotify(const QStringList &parts);
    void handleGroupMsgReply(const QStringList &parts);

    // 好友申请处理
    void onFriendApplyListClicked();
    void onFriendAcceptClicked();
    void onFriendRejectClicked();
    void handleFriendApplyListReply(const QStringList &parts);
    void handleFriendAcceptReply(const QStringList &parts);
    void handleFriendRejectReply(const QStringList &parts);
    void handleFriendAcceptNotify(const QStringList &parts);
    void handleFriendRejectNotify(const QStringList &parts);

    // 历史消息
    void onHistoryMsgClicked();
    void handleHistoryMsgReply(const QStringList &parts);
    void onForwardMsgClicked();

    // 群成员管理
    void onGroupMembersClicked();
    void onGroupRemoveMemberClicked();
    void onGroupQuitClicked();
    void onGroupDismissClicked();
    void handleGroupMembersReply(const QStringList &parts);
    void handleGroupRemoveReply(const QStringList &parts);
    void handleGroupQuitReply(const QStringList &parts);
    void handleGroupDismissReply(const QStringList &parts);
    void handleGroupRemoveNotify(const QStringList &parts);
    void handleGroupDismissNotify(const QStringList &parts);

    // 心跳
    void sendHeartbeat();
    // 好友列表选择
    void onFriendItemClicked(QListWidgetItem *item);
    void onGroupItemClicked(QListWidgetItem *item);

    // 图片消息显示
    void displayImageMessage(const QString &from, const QString &imgPath, bool isGroup, const QString &groupId = "", const QString &msgId = "");
    void showImageViewer(const QString &imgPath);
    // 主动请求我的群列表
    void requestMyGroups();
    //void handleMyGroupsReply(const QStringList &parts);
    // 处理服务端返回的群列表响应
    void handleMyGroupsReply(const QStringList &parts);
    // 清空群列表（刷新前调用）
    void clearGroupList();
    void addGroupItem(const QString &groupId, const QString &groupName);
    QString getSelectedGroupId();
    QString getSelectedGroupName();
    // ========== 新增：刷新群列表按钮点击槽函数 ==========
    void onRefreshGroupListClicked();
private:
    // 初始化UI
    void initUI();
    void initLoginUI();
    void initMainUI();
    void updateChatHeader();

    // 网络工具
    void sendData(const QByteArray &data);
    QString getDeviceId();
    void requestImageFetch(const QString &msgId, const QString &serverPath);
    void handleImageDataBegin(const QStringList &parts);
    void handleImageDataSlice(const QByteArray &realData);
    void handleImageDataEnd(const QStringList &parts);
    void registerRecallableMessage(const QString &msgId, const QString &preview, bool isGroup, const QString &groupId);
    QString recallReasonToText(const QString &reasonCode) const;
    void trackDisplayedMessageLine(const QString &msgId, const QString &lineText, const QString &recalledLineText);
    bool replaceDisplayedMessageLineWithRecall(const QString &msgId);
    void trackDisplayedImageBlock(const QString &msgId, const QString &headerLine, const QString &recalledLineText);
    bool replaceDisplayedImageBlockWithRecall(const QString &msgId);

    // UI控件
    // 登录界面
    QWidget *m_loginWidget;
    QLineEdit *m_leUsername;
    QLineEdit *m_lePassword;
    QPushButton *m_btnRegister;
    QPushButton *m_btnLogin;
    //QListWidget *m_groupListWidget;      // 群聊列表控件（核心）
    // 主界面
    QWidget *m_mainWidget;
    QTabWidget *m_tabWidget;

    // 好友/群列表
    QListWidget *m_lwFriends;
    QListWidget *m_lwGroups;
    // 群聊相关控件
    QPushButton *m_btnGroupMsg; // 群消息发送按钮

    // 聊天区域
    QTextBrowser *m_teChatLog;
    QLineEdit *m_leInputMsg;
    QPushButton *m_btnSendMsg;
    QPushButton *m_btnSendImg;
    QPushButton *m_btnRecallMsg;

    QPushButton *m_btnHistoryMsg;
    QPushButton *m_btnForwardMsg;
    QLabel *m_lblChatHeader;
    // 状态变量
    QTcpSocket *m_tcpSocket;
    QString m_username;
    QString m_deviceId;
    QString m_currentChatUser; // 当前聊天的好友/群ID
    bool m_isGroupChat;        // 是否群聊
    //QString m_currentChatGroupId;        // 当前选中的群ID（可选）
    //QString m_lastSendContent;           // 最后发送的消息内容（失败恢复用）
    // 图片传输临时变量
    QString m_imgMsgId;
    QString m_imgFilePath;
    qint64 m_imgFileSize;
    int m_imgTotalSlice;

    // 最近发送的消息ID（用于撤回）
    QString m_lastPrivateMsgId;  // 私聊最后消息ID
    QString m_lastGroupMsgId;    // 群聊最后消息ID
    QString m_lastChatType;      // 最后消息类型："private"/"group"

    // 心跳定时器
    QTimer *m_heartbeatTimer;

    // 好友申请列表（临时存储）
    QStringList m_friendApplyList;

    // 待发送的消息内容（等待服务器确认）
    QString m_pendingMsgContent;
    QString m_pendingMsgType;

    struct MessageAnchor {
        QString msgId;
        QString sender;
        QString preview;
        bool isGroup = false;
        QString groupId;
        bool isEmpty() const { return msgId.isEmpty(); }
    } m_lastMsgAnchor;

    struct RecallableMessage {
        QString msgId;
        QString preview;
        bool isGroup = false;
        QString groupId;
        QDateTime createdAt;
        bool recalled = false;
    };

    struct PendingRecall {
        QString requestId;
        QString msgId;
        bool isGroup = false;
        QString groupId;
        QString preview;
    };

    struct DisplayedMessageLine {
        QString lineText;
        QString recalledLineText;
        bool recalled = false;
    };

    struct DisplayedImageBlock {
        QString headerLine;
        QString recalledLineText;
        bool recalled = false;
    };

    struct PendingImageInfo {
        QString from;
        bool isGroup;
        QString groupId;
    };

    struct ImageDownloadCtx {
        QString msgId;
        QString fileName;
        qint64 fileSize;
        int totalSlice;
        QMap<int, QByteArray> sliceMap;
    };

    QMap<QString, PendingImageInfo> m_pendingImageInfoMap;
    QMap<QString, ImageDownloadCtx> m_imageDownloadMap;
    QSet<QString> m_displayedImageMsgIds;
    QList<RecallableMessage> m_recentRecallableMessages;
    QMap<QString, PendingRecall> m_pendingRecallMap;
    QMap<QString, DisplayedMessageLine> m_displayedMessageLineMap;
    QMap<QString, DisplayedImageBlock> m_displayedImageBlockMap;
};

#endif // CHATCLIENT_H
