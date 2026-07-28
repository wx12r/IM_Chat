#ifndef KERNEL_H
#define KERNEL_H

#include <QObject>
#include<QTimer>
#include"logindia.h"
#include"mainwidget.h"
#include"./mediator/INetMediator.h"

class Kernel : public QObject
{
    Q_OBJECT
public:
    explicit Kernel(QObject *parent = nullptr);

public:
    static Kernel* pKernel;

public:
    LoginDia* m_pLoginDia;//登录框指针
    MainWidget* m_pMainWidget;//主聊天窗口指针
    INetMediator* m_pMediator;
    using PROTFUN=void (Kernel::*)(char* ,int  ,long );
    PROTFUN m_pArrProtFun[100];

    QTimer* m_pHeartbeatTimer;//心跳定时器

public:

    //各种处理函数
    void dealRegisterRs (char* pbuf,int len ,long from);
    void dealLoginRs (char* pbuf,int len ,long from);
    void dealFriendInfo(char* pbuf,int len ,long from);
    void dealChatMsgRs(char* pbuf,int len ,long from);
    void dealChatMsgRq(char* pbuf,int len ,long from);
    void dealAddFriendRs(char* pbuf,int len ,long from);
    void dealAddFriendRq(char* pbuf,int len ,long from);
    void dealFriendOffline(char* pbuf,int len ,long from);
    void dealHeartbeatRs(char* pbuf,int len ,long from);
    void dealDeleteFriendRs(char* pbuf, int len, long from);

public slots:
    void slots_recvLoginInfo(QString,QString);
    void slots_recvRegisterInfo(QString,QString,QString);
    void slots_recvMsgToServer(int ,QString);
    void slots_dealMyOffline();
    void slots_sendHeartbeat();//定时发送心跳包

public slots:
    void slots_recvServerData(char* pbuf,int len ,long from);
    void slots_addFriend(QString);//添加好友的槽函数
    void slots_deleteFriend(int friendId);//删除好友，向服务端发送请求

signals:
    void signals_sendDataTpClient(char* pbuf,int len,long from/*网络服务端用到的数据*/);



};

#endif // KERNEL_H
