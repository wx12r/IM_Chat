#ifndef LOGINDIA_H
#define LOGINDIA_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginDia; }
QT_END_NAMESPACE

class LoginDia : public QWidget
{
    Q_OBJECT

public:
    LoginDia(QWidget *parent = nullptr);
    ~LoginDia();

private slots:
    void on_pb_register_clicked();

    void on_pb_register_clear_clicked();

    void on_pb_login_clicked();

    void on_pb_clear_clicked();

signals:
    //注册
    void signals_sendRegisterInfo(QString name,QString tel,QString password);
    //登录
    void signals_sendLoginInfo(QString tel,QString password);

private:
    Ui::LoginDia *ui;


};
#endif // LOGINDIA_H
