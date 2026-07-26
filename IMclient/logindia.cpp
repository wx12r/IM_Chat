#include "logindia.h"
#include "ui_logindia.h"
#include"QMessageBox"
#include"QDebug"
LoginDia::LoginDia(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginDia)
{
    ui->setupUi(this);
}

LoginDia::~LoginDia()
{
    qDebug()<<"~LoginDia()";
    delete ui;
}


void LoginDia::on_pb_register_clicked()
{
    //先获取注册信息
    QString name=ui->le_name->text().trimmed();
    QString tel=ui->le_register_tel->text().trimmed();
    QString pass=ui->le_register_password->text().trimmed();
    QString passAgain=ui->le_pass_again->text().trimmed();
    // 调试打印：查看实际读取的值
        qDebug() << "name:" << name << "isEmpty:" << name.isEmpty();
        qDebug() << "tel:" << tel << "isEmpty:" << tel.isEmpty();
        qDebug() << "pass:" << pass << "isEmpty:" << pass.isEmpty();
        qDebug() << "passAgain:" << passAgain << "isEmpty:" << passAgain.isEmpty();

    //校验(上面四个信息都不能为空)
    if(name.isEmpty()||tel.isEmpty()||pass.isEmpty()||passAgain.isEmpty())
    {
        QMessageBox::warning(this,"警告","注册信息不能为空");
        return;
    }
    //电话号校验
    //位数
    if(tel.size()!=11)
    {
        QMessageBox::warning(this,"警告","电话号码太长或太短");
        return;
    }
    //是否合法
    for(int i=0;i<11;++i)
    {
        if(tel[i]<'0'||tel[i]>'9')
        {
            QMessageBox::warning(this,"警告","电话号只能为数字");
            return;
        }
    }
    //判断两次输入的字符是否一致
    if(pass!=passAgain)
    {
        QMessageBox::warning(this,"警告","两次输入的密码不一致，请重新输入");
        return;
    }
    //发送注册信息
    emit signals_sendRegisterInfo(name,tel,pass);


}

void LoginDia::on_pb_register_clear_clicked()
{
    ui->le_name->clear();
    ui->le_tel->clear();
    ui->le_password->clear();
    ui->le_pass_again->clear();
}


void LoginDia::on_pb_login_clicked()
{
    QString tel=ui->le_tel->text().trimmed();
    QString pass=ui->le_password->text().trimmed();

    if(tel.isEmpty()||pass.isEmpty())
    {
        QMessageBox::warning(this,"警告","登录信息不能为空");
        return;
    }
    //电话号校验
    //位数
    if(tel.size()!=11)
    {
        QMessageBox::warning(this,"警告","电话号码太长或太短");
        return;
    }
    //是否合法
    for(int i=0;i<11;++i)
    {
        if(tel[i]<'0'||tel[i]>'9')
        {
            QMessageBox::warning(this,"警告","电话号只能为数字");
            return;
        }
    }
    //发送登录信息
    emit signals_sendLoginInfo(tel,pass);
}


void LoginDia::on_pb_clear_clicked()
{
    ui->le_tel->clear();
    ui->le_password->clear();
}

