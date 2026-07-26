#include<iostream>
#include<Windows.h>
using namespace std;
#include"Kernel.h"


int main()
{
	Kernel kernel;
	//打开服务器
	if (!kernel.startServer())
	{
		cout << "打开服务器失败"<<endl;
		return 1;
	}
	while (true)
	{
		Sleep(5000);
		cout << "server is running" << endl;
	}

	//INetMediator* pUdp = new UdpMediator;
	////打开UDP网络
	//if (!pUdp->openNet())
	//{
	//	cout << "打开网络失败"<<endl;
	//	return 1;
	//}
	////发送一个数据
	//char s[] = "UDP hello";
	//pUdp->sendData(s,sizeof(s),inet_addr("127.0.0.1"));
	// 
	//INetMediator* pTcpServer = new TcpServerMediator;
	////打开TCp服务端网络
	//if (!pTcpServer->openNet())
	//{
	//	cout << "打开Tcp服务端失败" << endl;
	//	return 1;
	//}
	
	//INetMediator* pTcpClient = new TcpClientMediator;
	////打开TCp客户端网络
	//if (!pTcpClient->openNet())
	//{
	//	cout << "打开Tcp客户端失败" << endl;
	//	return 1;
	//}
	////客户端发送一个数据
	//char s1[] = "TCPServer hello";
	//pTcpClient->sendData(s1, sizeof(s1), inet_addr("127.0.0.1"));
	/*while (true)
	{
		Sleep(5000);
		cout << "server is running" << endl;
	}*/

	return 0;
}