#pragma once
#include"mediator/INetMediator.h"
#include<map>
#include<ctime>
#include"MySQL/CMySql.h"
#include"net/def.h"
#include<iostream>
using namespace std;
class Kernel
{
public:

	static Kernel* pKernel;
	CMySql m_sql;
	//成员变量函数指针
	typedef void (Kernel::* PFUN)(char* data, int len, unsigned long from);
	Kernel();
	~Kernel();

	//初始化函数指针数组
	void SetArrayFun();

	//打开服务器
	bool startServer();
	//关闭服务器
	void closeServer();
	//处理接收客户端的数据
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
	//处理心跳请求
	void dealHeartbeatRq(char* data, int len, unsigned long from);
	//根据自己的id查询自己和好友信息
	void sendUserInfoAndFriend(int userId);
	//根据用户id查询用户信息
	void getInfoById(int id, PROT_FRIEND_INFO* info/*根据用户id查询用户信息*/);

private:
	INetMediator* m_pMediator;
	//记录每个用户最近一次心跳的时间
	map<int, time_t> m_mapIdToLastHeartbeat;
public:
	//成员变量函数指针
	PFUN m_arrFun[PROT_BASE_COUNT];
	//保存在线用户的id和socket(登录时保存，下线时删除)
	map<int, SOCKET>m_mapIdToSocket;

};

