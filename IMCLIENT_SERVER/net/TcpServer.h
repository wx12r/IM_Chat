#pragma once
#include"INet.h"
#include<map>
#include<list>

class TcpServer :public INet
{
public:
	TcpServer(INetMediator* p);
	~TcpServer();

	//初始化网络
	bool initNet();
	//关闭网络
	void unInitNet();
	//接收数据
	void recvData();
	//发送数据
	bool sendData(char* data, int len, unsigned long to);
	//接受连接的线程（循环接受连接）
	static unsigned __stdcall acceptThread(void* lpVoid);
	//接收数据的线程函数（调用recvData()）
	static unsigned __stdcall recvThread(void* lpVoid);

private:
	//保存线程id和socket
	map<unsigned int, SOCKET>m_mapThreadIdToSocket;
	//保存线程句柄
	list<HANDLE>m_listHandle;
};