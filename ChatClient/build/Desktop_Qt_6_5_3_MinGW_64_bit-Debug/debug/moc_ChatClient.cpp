/****************************************************************************
** Meta object code from reading C++ file 'ChatClient.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../ChatClient.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ChatClient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSChatClientENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSChatClientENDCLASS = QtMocHelpers::stringData(
    "ChatClient",
    "onConnected",
    "",
    "onDisconnected",
    "onReadyRead",
    "onRegisterClicked",
    "onLoginClicked",
    "onLogoutClicked",
    "onFriendApplyClicked",
    "onFriendDeleteClicked",
    "onRefreshFriendListClicked",
    "onSendMsgClicked",
    "onSendImgClicked",
    "onSendImgSlice",
    "idx",
    "onRecallMsgClicked",
    "onCreateGroupClicked",
    "onAddGroupMemberClicked",
    "onGroupMsgClicked",
    "handleGroupCreateReply",
    "parts",
    "handleGroupAddReply",
    "handleGroupAddNotify",
    "handleGroupMsgReply",
    "onFriendApplyListClicked",
    "onFriendAcceptClicked",
    "onFriendRejectClicked",
    "handleFriendApplyListReply",
    "handleFriendAcceptReply",
    "handleFriendRejectReply",
    "handleFriendAcceptNotify",
    "handleFriendRejectNotify",
    "onHistoryMsgClicked",
    "handleHistoryMsgReply",
    "onForwardMsgClicked",
    "onGroupMembersClicked",
    "onGroupRemoveMemberClicked",
    "onGroupQuitClicked",
    "onGroupDismissClicked",
    "handleGroupMembersReply",
    "handleGroupRemoveReply",
    "handleGroupQuitReply",
    "handleGroupDismissReply",
    "handleGroupRemoveNotify",
    "handleGroupDismissNotify",
    "sendHeartbeat",
    "onFriendItemClicked",
    "QListWidgetItem*",
    "item",
    "onGroupItemClicked",
    "displayImageMessage",
    "from",
    "imgPath",
    "isGroup",
    "groupId",
    "msgId",
    "showImageViewer",
    "requestMyGroups",
    "handleMyGroupsReply",
    "clearGroupList",
    "addGroupItem",
    "groupName",
    "getSelectedGroupId",
    "getSelectedGroupName",
    "onRefreshGroupListClicked"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSChatClientENDCLASS_t {
    uint offsetsAndSizes[130];
    char stringdata0[11];
    char stringdata1[12];
    char stringdata2[1];
    char stringdata3[15];
    char stringdata4[12];
    char stringdata5[18];
    char stringdata6[15];
    char stringdata7[16];
    char stringdata8[21];
    char stringdata9[22];
    char stringdata10[27];
    char stringdata11[17];
    char stringdata12[17];
    char stringdata13[15];
    char stringdata14[4];
    char stringdata15[19];
    char stringdata16[21];
    char stringdata17[24];
    char stringdata18[18];
    char stringdata19[23];
    char stringdata20[6];
    char stringdata21[20];
    char stringdata22[21];
    char stringdata23[20];
    char stringdata24[25];
    char stringdata25[22];
    char stringdata26[22];
    char stringdata27[27];
    char stringdata28[24];
    char stringdata29[24];
    char stringdata30[25];
    char stringdata31[25];
    char stringdata32[20];
    char stringdata33[22];
    char stringdata34[20];
    char stringdata35[22];
    char stringdata36[27];
    char stringdata37[19];
    char stringdata38[22];
    char stringdata39[24];
    char stringdata40[23];
    char stringdata41[21];
    char stringdata42[24];
    char stringdata43[24];
    char stringdata44[25];
    char stringdata45[14];
    char stringdata46[20];
    char stringdata47[17];
    char stringdata48[5];
    char stringdata49[19];
    char stringdata50[20];
    char stringdata51[5];
    char stringdata52[8];
    char stringdata53[8];
    char stringdata54[8];
    char stringdata55[6];
    char stringdata56[16];
    char stringdata57[16];
    char stringdata58[20];
    char stringdata59[15];
    char stringdata60[13];
    char stringdata61[10];
    char stringdata62[19];
    char stringdata63[21];
    char stringdata64[26];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSChatClientENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSChatClientENDCLASS_t qt_meta_stringdata_CLASSChatClientENDCLASS = {
    {
        QT_MOC_LITERAL(0, 10),  // "ChatClient"
        QT_MOC_LITERAL(11, 11),  // "onConnected"
        QT_MOC_LITERAL(23, 0),  // ""
        QT_MOC_LITERAL(24, 14),  // "onDisconnected"
        QT_MOC_LITERAL(39, 11),  // "onReadyRead"
        QT_MOC_LITERAL(51, 17),  // "onRegisterClicked"
        QT_MOC_LITERAL(69, 14),  // "onLoginClicked"
        QT_MOC_LITERAL(84, 15),  // "onLogoutClicked"
        QT_MOC_LITERAL(100, 20),  // "onFriendApplyClicked"
        QT_MOC_LITERAL(121, 21),  // "onFriendDeleteClicked"
        QT_MOC_LITERAL(143, 26),  // "onRefreshFriendListClicked"
        QT_MOC_LITERAL(170, 16),  // "onSendMsgClicked"
        QT_MOC_LITERAL(187, 16),  // "onSendImgClicked"
        QT_MOC_LITERAL(204, 14),  // "onSendImgSlice"
        QT_MOC_LITERAL(219, 3),  // "idx"
        QT_MOC_LITERAL(223, 18),  // "onRecallMsgClicked"
        QT_MOC_LITERAL(242, 20),  // "onCreateGroupClicked"
        QT_MOC_LITERAL(263, 23),  // "onAddGroupMemberClicked"
        QT_MOC_LITERAL(287, 17),  // "onGroupMsgClicked"
        QT_MOC_LITERAL(305, 22),  // "handleGroupCreateReply"
        QT_MOC_LITERAL(328, 5),  // "parts"
        QT_MOC_LITERAL(334, 19),  // "handleGroupAddReply"
        QT_MOC_LITERAL(354, 20),  // "handleGroupAddNotify"
        QT_MOC_LITERAL(375, 19),  // "handleGroupMsgReply"
        QT_MOC_LITERAL(395, 24),  // "onFriendApplyListClicked"
        QT_MOC_LITERAL(420, 21),  // "onFriendAcceptClicked"
        QT_MOC_LITERAL(442, 21),  // "onFriendRejectClicked"
        QT_MOC_LITERAL(464, 26),  // "handleFriendApplyListReply"
        QT_MOC_LITERAL(491, 23),  // "handleFriendAcceptReply"
        QT_MOC_LITERAL(515, 23),  // "handleFriendRejectReply"
        QT_MOC_LITERAL(539, 24),  // "handleFriendAcceptNotify"
        QT_MOC_LITERAL(564, 24),  // "handleFriendRejectNotify"
        QT_MOC_LITERAL(589, 19),  // "onHistoryMsgClicked"
        QT_MOC_LITERAL(609, 21),  // "handleHistoryMsgReply"
        QT_MOC_LITERAL(631, 19),  // "onForwardMsgClicked"
        QT_MOC_LITERAL(651, 21),  // "onGroupMembersClicked"
        QT_MOC_LITERAL(673, 26),  // "onGroupRemoveMemberClicked"
        QT_MOC_LITERAL(700, 18),  // "onGroupQuitClicked"
        QT_MOC_LITERAL(719, 21),  // "onGroupDismissClicked"
        QT_MOC_LITERAL(741, 23),  // "handleGroupMembersReply"
        QT_MOC_LITERAL(765, 22),  // "handleGroupRemoveReply"
        QT_MOC_LITERAL(788, 20),  // "handleGroupQuitReply"
        QT_MOC_LITERAL(809, 23),  // "handleGroupDismissReply"
        QT_MOC_LITERAL(833, 23),  // "handleGroupRemoveNotify"
        QT_MOC_LITERAL(857, 24),  // "handleGroupDismissNotify"
        QT_MOC_LITERAL(882, 13),  // "sendHeartbeat"
        QT_MOC_LITERAL(896, 19),  // "onFriendItemClicked"
        QT_MOC_LITERAL(916, 16),  // "QListWidgetItem*"
        QT_MOC_LITERAL(933, 4),  // "item"
        QT_MOC_LITERAL(938, 18),  // "onGroupItemClicked"
        QT_MOC_LITERAL(957, 19),  // "displayImageMessage"
        QT_MOC_LITERAL(977, 4),  // "from"
        QT_MOC_LITERAL(982, 7),  // "imgPath"
        QT_MOC_LITERAL(990, 7),  // "isGroup"
        QT_MOC_LITERAL(998, 7),  // "groupId"
        QT_MOC_LITERAL(1006, 5),  // "msgId"
        QT_MOC_LITERAL(1012, 15),  // "showImageViewer"
        QT_MOC_LITERAL(1028, 15),  // "requestMyGroups"
        QT_MOC_LITERAL(1044, 19),  // "handleMyGroupsReply"
        QT_MOC_LITERAL(1064, 14),  // "clearGroupList"
        QT_MOC_LITERAL(1079, 12),  // "addGroupItem"
        QT_MOC_LITERAL(1092, 9),  // "groupName"
        QT_MOC_LITERAL(1102, 18),  // "getSelectedGroupId"
        QT_MOC_LITERAL(1121, 20),  // "getSelectedGroupName"
        QT_MOC_LITERAL(1142, 25)   // "onRefreshGroupListClicked"
    },
    "ChatClient",
    "onConnected",
    "",
    "onDisconnected",
    "onReadyRead",
    "onRegisterClicked",
    "onLoginClicked",
    "onLogoutClicked",
    "onFriendApplyClicked",
    "onFriendDeleteClicked",
    "onRefreshFriendListClicked",
    "onSendMsgClicked",
    "onSendImgClicked",
    "onSendImgSlice",
    "idx",
    "onRecallMsgClicked",
    "onCreateGroupClicked",
    "onAddGroupMemberClicked",
    "onGroupMsgClicked",
    "handleGroupCreateReply",
    "parts",
    "handleGroupAddReply",
    "handleGroupAddNotify",
    "handleGroupMsgReply",
    "onFriendApplyListClicked",
    "onFriendAcceptClicked",
    "onFriendRejectClicked",
    "handleFriendApplyListReply",
    "handleFriendAcceptReply",
    "handleFriendRejectReply",
    "handleFriendAcceptNotify",
    "handleFriendRejectNotify",
    "onHistoryMsgClicked",
    "handleHistoryMsgReply",
    "onForwardMsgClicked",
    "onGroupMembersClicked",
    "onGroupRemoveMemberClicked",
    "onGroupQuitClicked",
    "onGroupDismissClicked",
    "handleGroupMembersReply",
    "handleGroupRemoveReply",
    "handleGroupQuitReply",
    "handleGroupDismissReply",
    "handleGroupRemoveNotify",
    "handleGroupDismissNotify",
    "sendHeartbeat",
    "onFriendItemClicked",
    "QListWidgetItem*",
    "item",
    "onGroupItemClicked",
    "displayImageMessage",
    "from",
    "imgPath",
    "isGroup",
    "groupId",
    "msgId",
    "showImageViewer",
    "requestMyGroups",
    "handleMyGroupsReply",
    "clearGroupList",
    "addGroupItem",
    "groupName",
    "getSelectedGroupId",
    "getSelectedGroupName",
    "onRefreshGroupListClicked"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSChatClientENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      55,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  344,    2, 0x08,    1 /* Private */,
       3,    0,  345,    2, 0x08,    2 /* Private */,
       4,    0,  346,    2, 0x08,    3 /* Private */,
       5,    0,  347,    2, 0x08,    4 /* Private */,
       6,    0,  348,    2, 0x08,    5 /* Private */,
       7,    0,  349,    2, 0x08,    6 /* Private */,
       8,    0,  350,    2, 0x08,    7 /* Private */,
       9,    0,  351,    2, 0x08,    8 /* Private */,
      10,    0,  352,    2, 0x08,    9 /* Private */,
      11,    0,  353,    2, 0x08,   10 /* Private */,
      12,    0,  354,    2, 0x08,   11 /* Private */,
      13,    1,  355,    2, 0x08,   12 /* Private */,
      15,    0,  358,    2, 0x08,   14 /* Private */,
      16,    0,  359,    2, 0x08,   15 /* Private */,
      17,    0,  360,    2, 0x08,   16 /* Private */,
      18,    0,  361,    2, 0x08,   17 /* Private */,
      19,    1,  362,    2, 0x08,   18 /* Private */,
      21,    1,  365,    2, 0x08,   20 /* Private */,
      22,    1,  368,    2, 0x08,   22 /* Private */,
      23,    1,  371,    2, 0x08,   24 /* Private */,
      24,    0,  374,    2, 0x08,   26 /* Private */,
      25,    0,  375,    2, 0x08,   27 /* Private */,
      26,    0,  376,    2, 0x08,   28 /* Private */,
      27,    1,  377,    2, 0x08,   29 /* Private */,
      28,    1,  380,    2, 0x08,   31 /* Private */,
      29,    1,  383,    2, 0x08,   33 /* Private */,
      30,    1,  386,    2, 0x08,   35 /* Private */,
      31,    1,  389,    2, 0x08,   37 /* Private */,
      32,    0,  392,    2, 0x08,   39 /* Private */,
      33,    1,  393,    2, 0x08,   40 /* Private */,
      34,    0,  396,    2, 0x08,   42 /* Private */,
      35,    0,  397,    2, 0x08,   43 /* Private */,
      36,    0,  398,    2, 0x08,   44 /* Private */,
      37,    0,  399,    2, 0x08,   45 /* Private */,
      38,    0,  400,    2, 0x08,   46 /* Private */,
      39,    1,  401,    2, 0x08,   47 /* Private */,
      40,    1,  404,    2, 0x08,   49 /* Private */,
      41,    1,  407,    2, 0x08,   51 /* Private */,
      42,    1,  410,    2, 0x08,   53 /* Private */,
      43,    1,  413,    2, 0x08,   55 /* Private */,
      44,    1,  416,    2, 0x08,   57 /* Private */,
      45,    0,  419,    2, 0x08,   59 /* Private */,
      46,    1,  420,    2, 0x08,   60 /* Private */,
      49,    1,  423,    2, 0x08,   62 /* Private */,
      50,    5,  426,    2, 0x08,   64 /* Private */,
      50,    4,  437,    2, 0x28,   70 /* Private | MethodCloned */,
      50,    3,  446,    2, 0x28,   75 /* Private | MethodCloned */,
      56,    1,  453,    2, 0x08,   79 /* Private */,
      57,    0,  456,    2, 0x08,   81 /* Private */,
      58,    1,  457,    2, 0x08,   82 /* Private */,
      59,    0,  460,    2, 0x08,   84 /* Private */,
      60,    2,  461,    2, 0x08,   85 /* Private */,
      62,    0,  466,    2, 0x08,   88 /* Private */,
      63,    0,  467,    2, 0x08,   89 /* Private */,
      64,    0,  468,    2, 0x08,   90 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   14,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 47,   48,
    QMetaType::Void, 0x80000000 | 47,   48,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Bool, QMetaType::QString, QMetaType::QString,   51,   52,   53,   54,   55,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Bool, QMetaType::QString,   51,   52,   53,   54,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Bool,   51,   52,   53,
    QMetaType::Void, QMetaType::QString,   52,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   54,   61,
    QMetaType::QString,
    QMetaType::QString,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject ChatClient::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSChatClientENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSChatClientENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSChatClientENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ChatClient, std::true_type>,
        // method 'onConnected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onDisconnected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onReadyRead'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRegisterClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLoginClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLogoutClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFriendApplyClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFriendDeleteClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRefreshFriendListClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSendMsgClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSendImgClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSendImgSlice'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onRecallMsgClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onCreateGroupClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddGroupMemberClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onGroupMsgClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handleGroupCreateReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupAddReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupAddNotify'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupMsgReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'onFriendApplyListClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFriendAcceptClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFriendRejectClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handleFriendApplyListReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleFriendAcceptReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleFriendRejectReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleFriendAcceptNotify'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleFriendRejectNotify'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'onHistoryMsgClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handleHistoryMsgReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'onForwardMsgClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onGroupMembersClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onGroupRemoveMemberClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onGroupQuitClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onGroupDismissClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handleGroupMembersReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupRemoveReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupQuitReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupDismissReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupRemoveNotify'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'handleGroupDismissNotify'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'sendHeartbeat'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFriendItemClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QListWidgetItem *, std::false_type>,
        // method 'onGroupItemClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QListWidgetItem *, std::false_type>,
        // method 'displayImageMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'displayImageMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'displayImageMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'showImageViewer'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'requestMyGroups'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'handleMyGroupsReply'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QStringList &, std::false_type>,
        // method 'clearGroupList'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'addGroupItem'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'getSelectedGroupId'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'getSelectedGroupName'
        QtPrivate::TypeAndForceComplete<QString, std::false_type>,
        // method 'onRefreshGroupListClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void ChatClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ChatClient *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->onConnected(); break;
        case 1: _t->onDisconnected(); break;
        case 2: _t->onReadyRead(); break;
        case 3: _t->onRegisterClicked(); break;
        case 4: _t->onLoginClicked(); break;
        case 5: _t->onLogoutClicked(); break;
        case 6: _t->onFriendApplyClicked(); break;
        case 7: _t->onFriendDeleteClicked(); break;
        case 8: _t->onRefreshFriendListClicked(); break;
        case 9: _t->onSendMsgClicked(); break;
        case 10: _t->onSendImgClicked(); break;
        case 11: _t->onSendImgSlice((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 12: _t->onRecallMsgClicked(); break;
        case 13: _t->onCreateGroupClicked(); break;
        case 14: _t->onAddGroupMemberClicked(); break;
        case 15: _t->onGroupMsgClicked(); break;
        case 16: _t->handleGroupCreateReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 17: _t->handleGroupAddReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 18: _t->handleGroupAddNotify((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 19: _t->handleGroupMsgReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 20: _t->onFriendApplyListClicked(); break;
        case 21: _t->onFriendAcceptClicked(); break;
        case 22: _t->onFriendRejectClicked(); break;
        case 23: _t->handleFriendApplyListReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 24: _t->handleFriendAcceptReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 25: _t->handleFriendRejectReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 26: _t->handleFriendAcceptNotify((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 27: _t->handleFriendRejectNotify((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 28: _t->onHistoryMsgClicked(); break;
        case 29: _t->handleHistoryMsgReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 30: _t->onForwardMsgClicked(); break;
        case 31: _t->onGroupMembersClicked(); break;
        case 32: _t->onGroupRemoveMemberClicked(); break;
        case 33: _t->onGroupQuitClicked(); break;
        case 34: _t->onGroupDismissClicked(); break;
        case 35: _t->handleGroupMembersReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 36: _t->handleGroupRemoveReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 37: _t->handleGroupQuitReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 38: _t->handleGroupDismissReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 39: _t->handleGroupRemoveNotify((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 40: _t->handleGroupDismissNotify((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 41: _t->sendHeartbeat(); break;
        case 42: _t->onFriendItemClicked((*reinterpret_cast< std::add_pointer_t<QListWidgetItem*>>(_a[1]))); break;
        case 43: _t->onGroupItemClicked((*reinterpret_cast< std::add_pointer_t<QListWidgetItem*>>(_a[1]))); break;
        case 44: _t->displayImageMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[5]))); break;
        case 45: _t->displayImageMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4]))); break;
        case 46: _t->displayImageMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3]))); break;
        case 47: _t->showImageViewer((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 48: _t->requestMyGroups(); break;
        case 49: _t->handleMyGroupsReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 50: _t->clearGroupList(); break;
        case 51: _t->addGroupItem((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 52: { QString _r = _t->getSelectedGroupId();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 53: { QString _r = _t->getSelectedGroupName();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 54: _t->onRefreshGroupListClicked(); break;
        default: ;
        }
    }
}

const QMetaObject *ChatClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ChatClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSChatClientENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ChatClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 55)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 55;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 55)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 55;
    }
    return _id;
}
QT_WARNING_POP
