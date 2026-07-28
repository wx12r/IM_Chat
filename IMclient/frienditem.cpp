#include "frienditem.h"
#include "ui_frienditem.h"
#include"./net/def.h"
#include<QBitmap>
#include<QDebug>
#include<QTime>
#include<QMenu>
#include<QAction>
#include<QMouseEvent>
frienditem::frienditem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::frienditem),m_pChatDia(nullptr)
{
    ui->setupUi(this);
    //为头像按钮安装事件过滤器，拦截右键点击
    ui->pb_friImg->installEventFilter(this);
}

frienditem::~frienditem()
{
     qDebug()<<"~frienditem()";
     if(m_pChatDia)
     {
         m_pChatDia->close();
         delete m_pChatDia;
         m_pChatDia=nullptr;
     }
    delete ui;
}
void frienditem::setInfo(int userid,int iconid,QString name,QString feeling,int status)
{
    friendId=userid;
    m_iconId=iconid;
    m_status=status;
    if(status==DEF_STATUS_ONLINE)//在线，彩色图
    {
    ui->pb_friImg->setIcon(QIcon(QString(":/tx/%1.png").arg(iconid)));

    }else if(status==DEF_STATUS_OFFLINE)//离线，黑白图
    {
    ui->pb_friImg->setIcon(QBitmap(QString(":/tx/%1.png").arg(iconid)));
    }
    ui->l_name->setText(name);
    ui->l_feeling->setText(feeling);
}

void frienditem::on_pb_friImg_clicked()
{
    if(!m_pChatDia)
    {
        m_pChatDia=new chatdia;
        m_pChatDia->setWindowTitle(QString("与%1的聊天").arg(ui->l_name->text()));
        {
            connect(m_pChatDia,SIGNAL(signals_SendMsg(QString)),this,SLOT(slots_recvMsgAndSend(QString )));
        }
    }
    m_pChatDia->show();
}
void frienditem::slots_recvMsgAndSend(QString msg)
{
    qDebug()<<"slots_recvMsgAndSend"<<msg;
    //给上层传递内容（朋友的id，聊天内容）
    emit signals_sendIdMsg(friendId,msg);

}
void frienditem::setChatMsg(QString msg)
{
    if(!m_pChatDia)
    {
        m_pChatDia=new chatdia;
        m_pChatDia->setWindowTitle(QString("与%1的聊天").arg(ui->l_name->text()));
        {
            connect(m_pChatDia,SIGNAL(signals_SendMsg(QString)),this,SLOT(slots_recvMsgAndSend(QString )));
        }
    }
    QString friName=ui->l_name->text();
    m_pChatDia->showChatMsg(QString("<font color='gray'>%1[%2]:%3</font>").arg(friName).arg(QTime::currentTime().toString("hh:mm:ss")).arg(msg));
}
QString frienditem::getFriendName()
{
    return ui->l_name->text();
}
void frienditem::setFriendOffline()
{
    ui->pb_friImg->setIcon(QBitmap(QString(":/tx/%1.png").arg(m_iconId)));
    m_status=DEF_STATUS_OFFLINE;

}
//拦截头像按钮上的右键点击，弹出“删除好友”菜单
bool frienditem::eventFilter(QObject* watched, QEvent* event)
{
    if(watched==ui->pb_friImg && event->type()==QEvent::MouseButtonPress)
    {
        QMouseEvent* me=static_cast<QMouseEvent*>(event);
        if(me->button()==Qt::RightButton)
        {
            QMenu menu;
            QAction* pDelete=menu.addAction("删除好友");
            QAction* pSel=menu.exec(me->globalPos());
            if(pSel==pDelete)
            {
                emit signals_deleteFriendReq(friendId);
            }
            return true;
        }
    }
    return QWidget::eventFilter(watched,event);
}
//在好友项其余区域右键也弹出“删除好友”菜单
void frienditem::contextMenuEvent(QContextMenuEvent* event)
{
    QMenu menu;
    QAction* pDelete = menu.addAction("删除好友");
    QAction* pSel = menu.exec(event->globalPos());
    if(pSel == pDelete)
    {
        //向上层发送删除该好友的请求（携带好友id）
        emit signals_deleteFriendReq(friendId);
    }
}
