#pragma once
#include"mediator/INetMediator.h"
#include<map>
#include"MySQL/CMySql.h"
#include"net/def.h"
#include<iostream>
#include<ctime>
using namespace std;
class Kernel
{
public:

	static Kernel* pKernel;
	CMySql m_sql;
	//定义类成员函数指针
	typedef void (Kernel::* PFUN)(char* data, int len, unsigned long from);
	Kernel();
	~Kernel();

	//初始化函数指针数组
	void SetArrayFun();

	//打开服务端
	bool startServer();
	//关闭服务端
	void closeServer();
	//处理接收客户端数据
	void dealData(char* data,int len,unsigned long from);
	//处理注册请求
	void dealRegisterRq(char* data, int len, unsigned long from);
	//处理登录请求
	void dealLoginRq(char* data, int len, unsigned long from);
	//处理下线请求
	void dealOfflineRq(char* data, int len, unsigned long from);
	//处理聊天请求
	void dealChatRq(char* data, int len, unsigned long from);
	//处理添加好友请求
	void dealAddFriendRq(char* data, int len, unsigned long from);
	//处理添加好友回复
	void dealAddFriendRs(char* data, int len, unsigned long from);
	//handle delete-friend request
	void dealDeleteFriendRq(char* data, int len, unsigned long from);
	//handle heartbeat request
	void dealHeartbeatRq(char* data, int len, unsigned long from);
	//根据自己的id查询到自己和好友信息
	void sendUserInfoAndFriend(int userId);
	//根据用户id查询用户信息
	void getInfoById(int id, PROT_FRIEND_INFO* info/*输出参数，根据id查询到的信息*/);

private:
	INetMediator* m_pMediator;
public:
	//定义类成员函数指针
	PFUN m_arrFun[PROT_BASE_COUNT];
	//保存上线用户的id和socket(上线时保存，下线时删除)
	map<int, SOCKET>m_mapIdToSocket;
	//record last heartbeat time per user id (login saves, heartbeat updates)
	map<int, time_t> m_mapIdToLastHeartbeat;

};

