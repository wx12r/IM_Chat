#include "frienditem.h"
#include "ui_frienditem.h"
#include"./net/def.h"
#include<QBitmap>
#include<QDebug>
#include<QTime>
frienditem::frienditem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::frienditem),m_pChatDia(nullptr)
{
    ui->setupUi(this);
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
