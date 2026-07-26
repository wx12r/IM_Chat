#include "chatdia.h"
#include "ui_chatdia.h"
#include<QMessageBox>
#include<QTime>
#include<QDebug>
chatdia::chatdia(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::chatdia)
{
    ui->setupUi(this);
}

chatdia::~chatdia()
{
     qDebug()<<"~chatdia()";
    delete ui;
}

void chatdia::on_pb_send_clicked()
{
    //先获取聊天内容
    QString msg=ui->te_inputmsg->toPlainText();
    if(msg.isEmpty())
    {
        QMessageBox::information(this,"提示","发送的信息不能为空");
        return;
    }
    //获取带格式的文本
    msg=ui->te_inputmsg->toHtml();
    ui->tb_chatmsg->append(QString("<font color='gray'>我[%1]:"
        "</font><p><font font-weight:bold color='black'size='5'>%2</p>")
                           .arg(QTime::currentTime().toString("hh:mm:ss")).arg(msg));
    //给上层发送聊天内容
    emit signals_SendMsg(msg);

}
void chatdia::showChatMsg(QString msg)
{
    ui->tb_chatmsg->append(msg);
}

void chatdia::on_pb_clear_clicked()
{
    ui->te_inputmsg->clear();
}

