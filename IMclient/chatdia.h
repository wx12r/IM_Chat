#ifndef CHATDIA_H
#define CHATDIA_H

#include <QWidget>

namespace Ui {
class chatdia;
}

class chatdia : public QWidget
{
    Q_OBJECT

public:
    explicit chatdia(QWidget *parent = nullptr);
    ~chatdia();

private slots:
    void on_pb_send_clicked();

    void on_pb_clear_clicked();

private:
    Ui::chatdia *ui;
signals:
    //给上层发送聊天内容
    void signals_SendMsg(QString);
public:
    void showChatMsg(QString);

};

#endif // CHATDIA_H
