#pragma once
//#include"../net/INet.h"
class INet;
class INetMediator
{
public:
	INetMediator():m_pNet(nullptr){}
	~INetMediator() {}

	//打开网络
	virtual bool openNet()=0;
	//转发数据
	//data:要转发的数据是什么
	//len：转发的数据的长度
	//from：数据从哪来，UDP：IP TCP：socket
	virtual void transmitData(char* data,int len,unsigned long from)=0;
	//发送数据
	//data:要发送的数据是什么
	//len：发送的数据的长度
	//to：数据发给谁，UDP：IP TCP：socket
	virtual bool sendData(char* data, int len, unsigned long to) = 0;
	//关闭网络
	virtual void closeNet() = 0;

protected:
	INet* m_pNet;

};