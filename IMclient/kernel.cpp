#include "kernel.h"
#include <QDebug>
#include"./net/def.h"
#include<QMessageBox>
#include"mainwidget.h"
#include"./mediator/TcpClientMediator.h"

#define SEND_BUF_TO_CLIENT(TYPE,NAME)\
{\
int len=sizeof(TYPE);\
char *pbuf=new char[len];\
memcpy(pbuf,&NAME,len);\
emit signals_sendDataTpClient( pbuf,len,0);\
}

Kernel* Kernel::pKernel = nullptr;

Kernel::Kernel(QObject *parent) : QObject(parent),m_pLoginDia(new LoginDia),m_pMainWidget(nullptr)
{
    pKernel = this;

    m_pArrProtFun[DEF_REGISTER_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealRegisterRs;
    m_pArrProtFun[DEF_LOGIN_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealLoginRs;
    m_pArrProtFun[DEF_FRIEND_INFO-DEF_BASE_PACKAGETYPE]=&Kernel::dealFriendInfo;
    m_pArrProtFun[DEF_CHATMSG_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealChatMsgRs;
    m_pArrProtFun[DEF_CHATMSG_RQ-DEF_BASE_PACKAGETYPE]=&Kernel::dealChatMsgRq;
    m_pArrProtFun[DEF_ADD_FRIEND_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealAddFriendRs;
    m_pArrProtFun[DEF_ADD_FRIEND_RQ-DEF_BASE_PACKAGETYPE]=&Kernel::dealAddFriendRq;
    m_pArrProtFun[DEF_FRIEND_OFFLINE-DEF_BASE_PACKAGETYPE]=&Kernel::dealFriendOffline;
    m_pArrProtFun[DEF_HEARTBEAT_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealHeartbeatRs;
    m_pArrProtFun[DEF_DELETE_FRIEND_RS-DEF_BASE_PACKAGETYPE]=&Kernel::dealDeleteFriendRs;


    //绑定注册的
    connect(m_pLoginDia,SIGNAL(signals_sendRegisterInfo(QString ,QString ,QString )),
            this,SLOT(slots_recvRegisterInfo(QString,QString,QString)));

    //绑定登录的
    connect(m_pLoginDia,SIGNAL(signals_sendLoginInfo(QString ,QString )),
            this,SLOT( slots_recvLoginInfo(QString,QString)));

    connect(this,SIGNAL(signals_sendDataTpClient(char* ,int ,long )),
            this,SLOT( slots_recvServerData(char* ,int  ,long )));
    m_pLoginDia->show();


    //创建心跳定时器，定时向服务端发送心跳包
    m_pHeartbeatTimer = new QTimer(this);
    connect(m_pHeartbeatTimer, SIGNAL(timeout()), this, SLOT(slots_sendHeartbeat()));


    //打开客户端网络
    m_pMediator=new TcpClientMediator;
    if(!m_pMediator->openNet())
    {
        QMessageBox::about(m_pLoginDia,"提示","打开网络失败");
    }


}

void Kernel::slots_recvRegisterInfo(QString name,QString tel,QString pass)
{
    PROT_REGISTER_INFO_RQ registerInfoRq;
    strcpy_s(registerInfoRq.name,DEF_NAME_LEN,name.toLocal8Bit().constData());
    strcpy_s(registerInfoRq.tel,DEF_TEL_LEN,tel.toLocal8Bit().constData());
    strcpy_s(registerInfoRq.pass,DEF_PASS_LEN,pass.toLocal8Bit().constData());
    m_pMediator->sendData((char*)&registerInfoRq, sizeof(registerInfoRq), 0);
}
//统一接收服务端返回的数据
void Kernel::slots_recvServerData(char* pbuf,int len ,long from){
    qDebug()<<"slots_recvServerData 收到了服务端返回的数据：";

    //取出协议类型
    packageType type=*(packageType*)pbuf;
    if(type>=DEF_BASE_PACKAGETYPE)//初步判断是否合法
    {
    (this ->* m_pArrProtFun[type-DEF_BASE_PACKAGETYPE])(pbuf,len,from);

    }
    delete []pbuf;
    pbuf=nullptr;

}
void Kernel::slots_recvLoginInfo(QString tel,QString pass)
{
    PROT_LOGIN_RQ loginRq;
    strcpy_s(loginRq.tel,DEF_TEL_LEN,tel.toLocal8Bit().constData());
    strcpy_s(loginRq.pass,DEF_PASS_LEN,pass.toLocal8Bit().constData());
    m_pMediator->sendData((char*)&loginRq, sizeof(loginRq), 0);
}
void Kernel::dealLoginRs (char* pbuf,int len ,long from)
{
    PROT_LOGIN_RS*  pLoginRs=(PROT_LOGIN_RS*)pbuf;
    if(pLoginRs->result==DEF_LOGIN_SUC)
    {
        qDebug()<<"登录成功";
        //隐藏登录框
        m_pLoginDia->hide();
        //先存储自己的ID
         m_pMainWidget =new MainWidget;
        m_pMainWidget->setMyId(pLoginRs->userId);
        //显示主聊天窗口
        m_pMainWidget->show();
        {
            //保证m_pMainWidget创建后，才能绑定
            connect(m_pMainWidget,SIGNAL(signals_SendMsgToKernel(int ,QString)),this,SLOT(slots_recvMsgToServer(int ,QString)));
            connect(m_pMainWidget,SIGNAL(signals_addFriend(QString)),this,SLOT(slots_addFriend(QString)));
            connect(m_pMainWidget,SIGNAL(signals_deleteFriend(int)),this,SLOT(slots_deleteFriend(int)));
            connect(m_pMainWidget,SIGNAL(signals_notifyOffline()),this,SLOT(slots_dealMyOffline()));
        }
        //登录成功后启动心跳定时器，30秒一次
        m_pHeartbeatTimer->start(30000);

    }


    else  if(pLoginRs->result==DEF_LOGIN_NOT_EXIST)
    {
        QMessageBox::information(nullptr,"提示","用户不存在");

    }
    else  if(pLoginRs->result==DEF_LOGIN_PASS_ERR)
    {
        QMessageBox::information(nullptr,"提示","密码错误");

    }

}
 void Kernel::dealRegisterRs (char* pbuf,int len ,long from)
 {
    qDebug()<<"dealRegisterRs";
    PROT_REGISTER_INFO_RS* pRegisterInfoRs=(PROT_REGISTER_INFO_RS*)pbuf;
    if(pRegisterInfoRs->result==DEF_REGISTER_SUC)
    {
        QMessageBox::information(nullptr,"提示","注册成功");
    }
    else if(pRegisterInfoRs->result==DEF_REGISTER_NAME_EXISTS)
    {
        QMessageBox::information(nullptr,"提示","用户名已存在");
    }
    else if(pRegisterInfoRs->result==DEF_REGISTER_TEL_EXISTS)
    {
        QMessageBox::information(nullptr,"提示","手机号已注册");
    }
    else
    {
        QMessageBox::information(nullptr,"提示","注册失败");
    }
 }
void Kernel::dealFriendInfo(char* pbuf,int len ,long from)
{
    qDebug()<<"dealFriendInfo";
    PROT_FRIEND_INFO*  pFriendInfo=(PROT_FRIEND_INFO*)pbuf;
    if(pFriendInfo->userId==m_pMainWidget->getMyId())//是自己的信息
    {
        //设置自己的信息
        m_pMainWidget->setMyselfInfo(pFriendInfo->iconId,QString::fromLocal8Bit(pFriendInfo->name),QString::fromLocal8Bit(pFriendInfo->feeling));

    }
    else
    {
        //朋友的信息
        m_pMainWidget->setFriendInfo(pFriendInfo->userId,pFriendInfo->iconId,QString::fromLocal8Bit(pFriendInfo->name),QString::fromLocal8Bit(pFriendInfo->feeling),pFriendInfo->status);
    }
}
void Kernel::dealChatMsgRs(char* pbuf,int len ,long from)
{
    qDebug()<<"dealChatMsgRs";
    PROT_CHATMSG_RS* pChatMsgRs=(PROT_CHATMSG_RS*)pbuf;
    if(pChatMsgRs->result==DEF_CHATMSG_SUC)
    {
        m_pMainWidget->setFriendChatMsg(pChatMsgRs->fromid,"已送达");
    }else if(pChatMsgRs->result==DEF_CHATMSG_FAIL)
    {
        m_pMainWidget->setFriendChatMsg(pChatMsgRs->fromid,"已下线");
    }


}
//接收来和某个朋友聊天的内容，并发送给服务端
void Kernel::slots_recvMsgToServer(int friendId,QString msg)
{
    PROT_CHATMSG_RQ chatmsgRq(m_pMainWidget->getMyId(),friendId);
    strcpy_s(chatmsgRq.chatmsg,DEF_CHATMSG_LEN,msg.toLocal8Bit().constData());
    m_pMediator->sendData((char*)&chatmsgRq, sizeof(chatmsgRq), 0);
}
void Kernel::dealChatMsgRq(char* pbuf,int len ,long from)
{
    qDebug()<<"dealChatMsgRq";
    PROT_CHATMSG_RQ* pChatMsgRq=(PROT_CHATMSG_RQ*)pbuf;
    m_pMainWidget->setFriendChatMsg(pChatMsgRq->myid,QString("<p><font font-weight:bold color='black' size='5'>%2</font></p>").arg(QString::fromLocal8Bit(pChatMsgRq->chatmsg)));

}
//添加好友，向服务端发送请求
void Kernel::slots_addFriend(QString friName)
{
   PROT_ADD_FRIEND_RQ addFriRq(m_pMainWidget->getMyId());
   strcpy_s(addFriRq.myname,DEF_NAME_LEN,m_pMainWidget->getMyName().toLocal8Bit().constData());
   strcpy_s(addFriRq.friendname,DEF_NAME_LEN,friName.toLocal8Bit().constData());
   m_pMediator->sendData((char*)&addFriRq, sizeof(addFriRq), 0);
}
//删除好友，向服务端发送请求
void Kernel::slots_deleteFriend(int friendId)
{
   PROT_DELETE_FRIEND_RQ deleteFriRq(m_pMainWidget->getMyId(),friendId);
   m_pMediator->sendData((char*)&deleteFriRq, sizeof(deleteFriRq), 0);
}
void Kernel::dealAddFriendRs(char* pbuf,int len ,long from)
{
        PROT_ADD_FRIEND_RS* pAddFriRs=(PROT_ADD_FRIEND_RS*)pbuf;
        if(pAddFriRs->result==DEF_ADD_FRIEND_ACCEPT)
        {
            QMessageBox::information(m_pMainWidget,"提示",QString("%1接受了你的好友申请").arg(QString::fromLocal8Bit(pAddFriRs->fromname)));
        }
        else if(pAddFriRs->result==DEF_ADD_FRIEND_REJECT)
        {
            QMessageBox::information(m_pMainWidget,"提示",QString("%1拒绝了你的好友申请").arg(QString::fromLocal8Bit(pAddFriRs->fromname)));
        }
        else if(pAddFriRs->result==DEF_ADD_FRIEND_OFFLINE)
        {
            QMessageBox::information(m_pMainWidget,"提示",QString("%1已下线").arg(QString::fromLocal8Bit(pAddFriRs->fromname)));
        }
        else if(pAddFriRs->result==DEF_ADD_FRIEND_NOTEXIT)
        {
            QMessageBox::information(m_pMainWidget,"提示",QString("%1用户不存在").arg(QString::fromLocal8Bit(pAddFriRs->fromname)));
        }
}
void Kernel::dealAddFriendRq(char* pbuf,int len ,long from)
{
    PROT_ADD_FRIEND_RQ* pAddFriRq=(PROT_ADD_FRIEND_RQ*)pbuf;
    QMessageBox::StandardButton but = QMessageBox::information(m_pMainWidget,"提示",
        QString("收到了来自%1的好友申请，是否同意？").arg(QString::fromLocal8Bit(pAddFriRq->myname)),
        QMessageBox::Yes|QMessageBox::No);
    if(but==QMessageBox::Yes)
    {
        PROT_ADD_FRIEND_RS addFriRs(m_pMainWidget->getMyId(),pAddFriRq->myid,DEF_ADD_FRIEND_ACCEPT);
        strcpy_s(addFriRs.fromname,DEF_NAME_LEN,m_pMainWidget->getMyName().toLocal8Bit().constData());
        strcpy_s(addFriRs.destname,DEF_NAME_LEN,pAddFriRq->myname);
        m_pMediator->sendData((char*)&addFriRs, sizeof(addFriRs), 0);
    }
    else
    {
        PROT_ADD_FRIEND_RS addFriRs(m_pMainWidget->getMyId(),pAddFriRq->myid,DEF_ADD_FRIEND_REJECT);
        strcpy_s(addFriRs.fromname,DEF_NAME_LEN,m_pMainWidget->getMyName().toLocal8Bit().constData());
        strcpy_s(addFriRs.destname,DEF_NAME_LEN,pAddFriRq->myname);
        m_pMediator->sendData((char*)&addFriRs, sizeof(addFriRs), 0);
    }
}
void Kernel::dealFriendOffline(char* pbuf,int len ,long from)
{
    qDebug()<<"dealFriendOffline";
    PROT_FRIEND_OFFLINE* pFriOff=(PROT_FRIEND_OFFLINE* )pbuf;
    m_pMainWidget->setFriendOffline(pFriOff->myid);

}
void Kernel::slots_dealMyOffline()
{
    PROT_FRIEND_OFFLINE myOff(m_pMainWidget->getMyId());
    m_pMediator->sendData((char*)&myOff, sizeof(myOff), 0);
    //停止并释放心跳定时器
    if(m_pHeartbeatTimer)
    {
        m_pHeartbeatTimer->stop();
        delete m_pHeartbeatTimer;
        m_pHeartbeatTimer=nullptr;
    }
    //关闭窗口，退出程序
    if(m_pLoginDia)
    {
        m_pLoginDia->close();
        delete m_pLoginDia;
        m_pLoginDia=nullptr;
    }
    if(m_pMainWidget)
    {
        m_pMainWidget->close();
        delete m_pMainWidget;
        m_pMainWidget=nullptr;
    }
}
//定时向服务端发送心跳包
void Kernel::slots_sendHeartbeat()
{
    if(m_pMainWidget)
    {
        PROT_HEARTBEAT_RQ rq(m_pMainWidget->getMyId());
        m_pMediator->sendData((char*)&rq, sizeof(rq), 0);
    }
}
//处理服务端的心跳回复
void Kernel::dealHeartbeatRs(char* pbuf,int len,long from)
{
    //收到心跳回复，什么也不用做
}
//处理删除好友的回复
void Kernel::dealDeleteFriendRs(char* pbuf, int len, long from)
{
    PROT_DELETE_FRIEND_RS* pRs = (PROT_DELETE_FRIEND_RS*)pbuf;
    // 从好友列表中移除该好友
    m_pMainWidget->removeFriend(pRs->friendId);
    QMessageBox::information(m_pMainWidget, "提示", "好友已删除");
}
