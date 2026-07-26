#pragma once
#define _WINSOCK_DEPRECATED_NO_WARNINGS
//#pragma comment(lib,"Ws2_32.lib")
#include<WinSock2.h>
#include<process.h>
#include"def.h"
#include<iostream>
using namespace std;
//#include"../mediator/INetMediator.h"
class INetMediator;

class INet
{
public:
	INet():m_sock(INVALID_SOCKET), m_handle(nullptr), m_bRunning(true), m_pMediator(nullptr){}
	virtual~INet(){}

	//初始化网络
	virtual bool initNet() = 0;
	//关闭网络
	virtual void unInitNet() = 0;
	//接收数据
	virtual void recvData()=0;
	//发送数据
	//data:要发送的数据
	//len：发送数据的长度
	//to：发给谁
	virtual bool sendData(char* data,int len,unsigned long to)=0;
protected:
	SOCKET m_sock;
	HANDLE m_handle;
	bool m_bRunning;
	INetMediator* m_pMediator;
};
