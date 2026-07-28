#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include"frienditem.h"
#include<list>
#include<QMenu>
using namespace std;
namespace Ui {
class MainWidget;
}

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

private:
    Ui::MainWidget *ui;

    int m_myId;//唯一表示用户的ID
    list<frienditem*>m_lstfriend;//存储的朋友列表
    QMenu* m_pMenu;//菜单的指针
public slots:
    void slots_dealMenuTrigger(QAction*);

public:
    void setMyId(int id){m_myId=id;}
    int getMyId(){return m_myId;}
    void setMyselfInfo(int iconid,QString name,QString feeling);
    void setFriendInfo(int userid,int iconid,QString name,QString feeling,int status);
    void setFriendChatMsg(int friendId,QString msg);
    QString getMyName();
    void setFriendOffline(int friendId);
    void removeFriend(int friendId);//从好友列表移除指定好友

signals:
    void signals_SendMsgToKernel(int ,QString);
    void signals_notifyOffline();


    void signals_addFriend(QString);
    void signals_deleteFriend(int friendId);//请求Kernel删除好友
private slots:
    void on_pb_menu_clicked();
    void on_pb_quit_clicked();
    void slots_deleteFriendReq(int friendId);//处理好友项右键删除请求
};

#endif // MAINWIDGET_H
