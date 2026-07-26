#pragma once
#include"INetMediator.h"

class TcpClientMediator :public INetMediator
{
public:
	TcpClientMediator();
	~TcpClientMediator();

	//打开网络
	bool openNet();
	//转发数据
	//data:要转发的数据是什么
	//len：转发的数据的长度
	//from：数据从哪来，UDP：IP TCP：socket
	void transmitData(char* data, int len, unsigned long from);
	//发送数据
	//data:要发送的数据是什么
	//len：发送的数据的长度
	//to：数据发给谁，UDP：IP TCP：socket
	bool sendData(char* data, int len, unsigned long to);
	//关闭网络
	void closeNet();


};