/****************************************************************************
** Meta object code from reading C++ file 'ChatClient.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../ChatClient.h"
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
    uint offsetsAndSizes[126];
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
    char stringdata34[22];
    char stringdata35[27];
    char stringdata36[19];
    char stringdata37[22];
    char stringdata38[24];
    char stringdata39[23];
    char stringdata40[21];
    char stringdata41[24];
    char stringdata42[24];
    char stringdata43[25];
    char stringdata44[14];
    char stringdata45[20];
    char stringdata46[17];
    char stringdata47[5];
    char stringdata48[19];
    char stringdata49[20];
    char stringdata50[5];
    char stringdata51[8];
    char stringdata52[8];
    char stringdata53[8];
    char stringdata54[16];
    char stringdata55[16];
    char stringdata56[20];
    char stringdata57[15];
    char stringdata58[13];
    char stringdata59[10];
    char stringdata60[19];
    char stringdata61[21];
    char stringdata62[26];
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
        QT_MOC_LITERAL(631, 21),  // "onGroupMembersClicked"
        QT_MOC_LITERAL(653, 26),  // "onGroupRemoveMemberClicked"
        QT_MOC_LITERAL(680, 18),  // "onGroupQuitClicked"
        QT_MOC_LITERAL(699, 21),  // "onGroupDismissClicked"
        QT_MOC_LITERAL(721, 23),  // "handleGroupMembersReply"
        QT_MOC_LITERAL(745, 22),  // "handleGroupRemoveReply"
        QT_MOC_LITERAL(768, 20),  // "handleGroupQuitReply"
        QT_MOC_LITERAL(789, 23),  // "handleGroupDismissReply"
        QT_MOC_LITERAL(813, 23),  // "handleGroupRemoveNotify"
        QT_MOC_LITERAL(837, 24),  // "handleGroupDismissNotify"
        QT_MOC_LITERAL(862, 13),  // "sendHeartbeat"
        QT_MOC_LITERAL(876, 19),  // "onFriendItemClicked"
        QT_MOC_LITERAL(896, 16),  // "QListWidgetItem*"
        QT_MOC_LITERAL(913, 4),  // "item"
        QT_MOC_LITERAL(918, 18),  // "onGroupItemClicked"
        QT_MOC_LITERAL(937, 19),  // "displayImageMessage"
        QT_MOC_LITERAL(957, 4),  // "from"
        QT_MOC_LITERAL(962, 7),  // "imgPath"
        QT_MOC_LITERAL(970, 7),  // "isGroup"
        QT_MOC_LITERAL(978, 7),  // "groupId"
        QT_MOC_LITERAL(986, 15),  // "showImageViewer"
        QT_MOC_LITERAL(1002, 15),  // "requestMyGroups"
        QT_MOC_LITERAL(1018, 19),  // "handleMyGroupsReply"
        QT_MOC_LITERAL(1038, 14),  // "clearGroupList"
        QT_MOC_LITERAL(1053, 12),  // "addGroupItem"
        QT_MOC_LITERAL(1066, 9),  // "groupName"
        QT_MOC_LITERAL(1076, 18),  // "getSelectedGroupId"
        QT_MOC_LITERAL(1095, 20),  // "getSelectedGroupName"
        QT_MOC_LITERAL(1116, 25)   // "onRefreshGroupListClicked"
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
      53,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  332,    2, 0x08,    1 /* Private */,
       3,    0,  333,    2, 0x08,    2 /* Private */,
       4,    0,  334,    2, 0x08,    3 /* Private */,
       5,    0,  335,    2, 0x08,    4 /* Private */,
       6,    0,  336,    2, 0x08,    5 /* Private */,
       7,    0,  337,    2, 0x08,    6 /* Private */,
       8,    0,  338,    2, 0x08,    7 /* Private */,
       9,    0,  339,    2, 0x08,    8 /* Private */,
      10,    0,  340,    2, 0x08,    9 /* Private */,
      11,    0,  341,    2, 0x08,   10 /* Private */,
      12,    0,  342,    2, 0x08,   11 /* Private */,
      13,    1,  343,    2, 0x08,   12 /* Private */,
      15,    0,  346,    2, 0x08,   14 /* Private */,
      16,    0,  347,    2, 0x08,   15 /* Private */,
      17,    0,  348,    2, 0x08,   16 /* Private */,
      18,    0,  349,    2, 0x08,   17 /* Private */,
      19,    1,  350,    2, 0x08,   18 /* Private */,
      21,    1,  353,    2, 0x08,   20 /* Private */,
      22,    1,  356,    2, 0x08,   22 /* Private */,
      23,    1,  359,    2, 0x08,   24 /* Private */,
      24,    0,  362,    2, 0x08,   26 /* Private */,
      25,    0,  363,    2, 0x08,   27 /* Private */,
      26,    0,  364,    2, 0x08,   28 /* Private */,
      27,    1,  365,    2, 0x08,   29 /* Private */,
      28,    1,  368,    2, 0x08,   31 /* Private */,
      29,    1,  371,    2, 0x08,   33 /* Private */,
      30,    1,  374,    2, 0x08,   35 /* Private */,
      31,    1,  377,    2, 0x08,   37 /* Private */,
      32,    0,  380,    2, 0x08,   39 /* Private */,
      33,    1,  381,    2, 0x08,   40 /* Private */,
      34,    0,  384,    2, 0x08,   42 /* Private */,
      35,    0,  385,    2, 0x08,   43 /* Private */,
      36,    0,  386,    2, 0x08,   44 /* Private */,
      37,    0,  387,    2, 0x08,   45 /* Private */,
      38,    1,  388,    2, 0x08,   46 /* Private */,
      39,    1,  391,    2, 0x08,   48 /* Private */,
      40,    1,  394,    2, 0x08,   50 /* Private */,
      41,    1,  397,    2, 0x08,   52 /* Private */,
      42,    1,  400,    2, 0x08,   54 /* Private */,
      43,    1,  403,    2, 0x08,   56 /* Private */,
      44,    0,  406,    2, 0x08,   58 /* Private */,
      45,    1,  407,    2, 0x08,   59 /* Private */,
      48,    1,  410,    2, 0x08,   61 /* Private */,
      49,    4,  413,    2, 0x08,   63 /* Private */,
      49,    3,  422,    2, 0x28,   68 /* Private | MethodCloned */,
      54,    1,  429,    2, 0x08,   72 /* Private */,
      55,    0,  432,    2, 0x08,   74 /* Private */,
      56,    1,  433,    2, 0x08,   75 /* Private */,
      57,    0,  436,    2, 0x08,   77 /* Private */,
      58,    2,  437,    2, 0x08,   78 /* Private */,
      60,    0,  442,    2, 0x08,   81 /* Private */,
      61,    0,  443,    2, 0x08,   82 /* Private */,
      62,    0,  444,    2, 0x08,   83 /* Private */,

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
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 46,   47,
    QMetaType::Void, 0x80000000 | 46,   47,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Bool, QMetaType::QString,   50,   51,   52,   53,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Bool,   50,   51,   52,
    QMetaType::Void, QMetaType::QString,   51,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QStringList,   20,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   53,   59,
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
        case 30: _t->onGroupMembersClicked(); break;
        case 31: _t->onGroupRemoveMemberClicked(); break;
        case 32: _t->onGroupQuitClicked(); break;
        case 33: _t->onGroupDismissClicked(); break;
        case 34: _t->handleGroupMembersReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 35: _t->handleGroupRemoveReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 36: _t->handleGroupQuitReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 37: _t->handleGroupDismissReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 38: _t->handleGroupRemoveNotify((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 39: _t->handleGroupDismissNotify((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 40: _t->sendHeartbeat(); break;
        case 41: _t->onFriendItemClicked((*reinterpret_cast< std::add_pointer_t<QListWidgetItem*>>(_a[1]))); break;
        case 42: _t->onGroupItemClicked((*reinterpret_cast< std::add_pointer_t<QListWidgetItem*>>(_a[1]))); break;
        case 43: _t->displayImageMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[4]))); break;
        case 44: _t->displayImageMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast< std::add_pointer_t<bool>>(_a[3]))); break;
        case 45: _t->showImageViewer((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 46: _t->requestMyGroups(); break;
        case 47: _t->handleMyGroupsReply((*reinterpret_cast< std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 48: _t->clearGroupList(); break;
        case 49: _t->addGroupItem((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 50: { QString _r = _t->getSelectedGroupId();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 51: { QString _r = _t->getSelectedGroupName();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 52: _t->onRefreshGroupListClicked(); break;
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
        if (_id < 53)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 53;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 53)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 53;
    }
    return _id;
}
QT_WARNING_POP
