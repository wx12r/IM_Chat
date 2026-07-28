#pragma once

#ifndef __DEF_H__
#define __DEF_H__
//定义UDP协议使用的端口
#define UDP_PORT (12345)
//定义TCP协议使用的端口
#define TCP_PORT (54321)
//等待TCP连接的队列的长度
#define TCP_LISTEN_MAX (100)
////函数指针数组的长度
#define PROT_BASE_COUNT (100)


#define DEF_NAME_LEN 30
#define DEF_TEL_LEN 20
#define DEF_PASS_LEN 20
#define DEF_FEELING_LEN 100
#define DEF_CHATMSG_LEN (1024*8)

#define DEF_BASE_PACKAGETYPE 1000
#define DEF_REGISTER_RQ (DEF_BASE_PACKAGETYPE+0)
#define DEF_REGISTER_RS (DEF_BASE_PACKAGETYPE+1)

#define DEF_LOGIN_RQ    (DEF_BASE_PACKAGETYPE+2)
#define DEF_LOGIN_RS    (DEF_BASE_PACKAGETYPE+3)

#define DEF_FRIEND_INFO (DEF_BASE_PACKAGETYPE+4)
//聊天请求和请求结果的回复
#define DEF_CHATMSG_RQ (DEF_BASE_PACKAGETYPE+5)
#define DEF_CHATMSG_RS (DEF_BASE_PACKAGETYPE+6)
//添加好友的请求和回复
#define DEF_ADD_FRIEND_RQ (DEF_BASE_PACKAGETYPE+7)
#define DEF_ADD_FRIEND_RS (DEF_BASE_PACKAGETYPE+8)

#define DEF_FRIEND_OFFLINE (DEF_BASE_PACKAGETYPE+9)

//心跳协议
#define DEF_HEARTBEAT_RQ    (DEF_BASE_PACKAGETYPE+10)
#define DEF_HEARTBEAT_RS    (DEF_BASE_PACKAGETYPE+11)
//删除好友协议
#define DEF_DELETE_FRIEND_RQ  (DEF_BASE_PACKAGETYPE+12)
#define DEF_DELETE_FRIEND_RS  (DEF_BASE_PACKAGETYPE+13)
//注册结果
#define DEF_REGISTER_SUC 0
#define DEF_REGISTER_NAME_EXISTS 1
#define DEF_REGISTER_TEL_EXISTS 2
//登录结果
#define DEF_LOGIN_SUC 0
#define DEF_LOGIN_NOT_EXIST 1
#define DEF_LOGIN_PASS_ERR 2
//用户状态，在线，离线
#define DEF_STATUS_ONLINE 0
#define DEF_STATUS_OFFLINE 1
//聊天请求回复的结果
#define DEF_CHATMSG_SUC 0
#define DEF_CHATMSG_FAIL 1

//添加好友请求回复(接受，拒绝，朋友下线，用户名不存在)
#define DEF_ADD_FRIEND_ACCEPT  0
#define DEF_ADD_FRIEND_REJECT  1
#define DEF_ADD_FRIEND_NOTEXIT  3
#define DEF_ADD_FRIEND_OFFLINE  2


using packageType =unsigned int;

//注册
//请求
struct PROT_REGISTER_INFO_RQ{
    packageType packType;//协议包类型
    char name[DEF_NAME_LEN];
    char tel[DEF_TEL_LEN];
    char pass[DEF_PASS_LEN];

    PROT_REGISTER_INFO_RQ():packType(DEF_REGISTER_RQ)
    {}

};
//回复
struct PROT_REGISTER_INFO_RS{
    packageType packType;//协议包类型
    int result;//注册结果
    PROT_REGISTER_INFO_RS() :packType(DEF_REGISTER_RS) {}
    PROT_REGISTER_INFO_RS(int _result):packType(DEF_REGISTER_RS),result(_result)
    {}

};
//登录
//请求
struct PROT_LOGIN_RQ{
    packageType packType;//协议包类型
    char tel[DEF_TEL_LEN];
    char pass[DEF_PASS_LEN];
    PROT_LOGIN_RQ():packType(DEF_LOGIN_RQ)
    {}
};

//回复
struct PROT_LOGIN_RS{
    packageType packType;//协议包类型
    int result;//登录结果
    int userId;//唯一标识某个用户
    PROT_LOGIN_RS() :packType(DEF_LOGIN_RS), result(0), userId(0) {}
    PROT_LOGIN_RS(int _result,int _userId):packType(DEF_LOGIN_RS),result(_result),userId(_userId)
    {}

};
//把自己和朋友的详细信息封装
struct PROT_FRIEND_INFO
{
    packageType packType;//协议包类型
    int userId;
    int iconId;//显示头像的图片的ID
    int status;//状态，是否在线
    char feeling[DEF_FEELING_LEN];
    char name[DEF_NAME_LEN];
    PROT_FRIEND_INFO() :packType(DEF_FRIEND_INFO) {}
    PROT_FRIEND_INFO(int _userId,int _iconId,int _status):packType(DEF_FRIEND_INFO),userId(_userId),
    iconId(_iconId),status(_status)
    {}
};
//聊天请求
struct PROT_CHATMSG_RQ{
    packageType packType;
    int myid;//我的id
    int friendId;//发送给朋友的id
    char chatmsg[DEF_CHATMSG_LEN];//聊天内容
    PROT_CHATMSG_RQ(int _myid,int _friendId):packType(DEF_CHATMSG_RQ),myid(_myid),friendId(_friendId)
    {}

};
//发送聊天请求的回复结果
struct PROT_CHATMSG_RS{
     packageType packType;
     int fromid;
     int destid;
     int result;//本次发送聊天请求的结果
     PROT_CHATMSG_RS(): packType(DEF_CHATMSG_RS){}
     PROT_CHATMSG_RS(int _fromid,int _destid,int _result):
         packType(DEF_CHATMSG_RS),fromid(_fromid),destid(_destid),result(_result)
     {}

};

struct PROT_ADD_FRIEND_RQ
{
    packageType packType;
    int myid;
    char myname[DEF_NAME_LEN];
    char friendname[DEF_NAME_LEN];
    PROT_ADD_FRIEND_RQ():packType(DEF_ADD_FRIEND_RQ){}
    PROT_ADD_FRIEND_RQ(int _myid):packType(DEF_ADD_FRIEND_RQ),myid(_myid)
    {}
};
struct PROT_ADD_FRIEND_RS
{
    packageType packType;
    int fromid;//回复方的id
    int destid;//收到回复 方的id
    char fromname[DEF_NAME_LEN];
    char destname[DEF_NAME_LEN];
    int  result;

    PROT_ADD_FRIEND_RS(int _fromid,int _destid,int _result):packType(DEF_ADD_FRIEND_RS)
      ,fromid(_fromid),destid(_destid),result(_result)
    {}
};

//好友下线发送的请求
struct PROT_FRIEND_OFFLINE{
    packageType packType;
    int myid;//下线方的id
    PROT_FRIEND_OFFLINE(int _myid):packType(DEF_FRIEND_OFFLINE),myid(_myid)
    {}

};

//心跳请求结构体
struct PROT_HEARTBEAT_RQ{
    packageType packType;
    int userId;
    PROT_HEARTBEAT_RQ(int _userId=0):packType(DEF_HEARTBEAT_RQ),userId(_userId){}
};

//心跳回复结构体
struct PROT_HEARTBEAT_RS{
    packageType packType;
    int userId;
    PROT_HEARTBEAT_RS(int _userId=0):packType(DEF_HEARTBEAT_RS),userId(_userId){}
};

//删除好友请求
struct PROT_DELETE_FRIEND_RQ{
    packageType packType;
    int myid;
    int friendId;
    PROT_DELETE_FRIEND_RQ(int _myid=0,int _friendId=0):packType(DEF_DELETE_FRIEND_RQ),myid(_myid),friendId(_friendId){}
};

//删除好友回复
struct PROT_DELETE_FRIEND_RS{
    packageType packType;
    int result;
    int friendId;
    PROT_DELETE_FRIEND_RS(int _result=0,int _friendId=0):packType(DEF_DELETE_FRIEND_RS),result(_result),friendId(_friendId){}
};

#endif //__DEF_H__
