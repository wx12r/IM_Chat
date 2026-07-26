#include"TcpServer.h"
#include"../mediator/TcpServerMediator.h"

TcpServer::TcpServer(INetMediator* p) {
	m_pMediator = p;
}
TcpServer::~TcpServer() {}

//初始化网络(加载库，创建套接字，绑定IP和端口号，监听，创建接受连接的线程)
bool TcpServer::initNet() {
	//1.加载库
	WORD version = MAKEWORD(2,2);
	WSADATA data{};
	int err = WSAStartup(version,&data);
	if (0!=err)
	{
		cout << "WSAStartup fail" << endl;
		return false;
	}
	if (2!=HIBYTE(data.wVersion)||2!=LOBYTE(data.wVersion))
	{
		cout << "WSAStartup Version fail" << endl;
		return false;
	}
	else
	{
		cout << "WSAStartup success" << endl;

	}
	//2.创建套接字
	m_sock = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
	if (INVALID_SOCKET==m_sock)
	{
		cout << "socket error" <<WSAGetLastError()<< endl;
		return false;
	}
	else
	{
		cout << "socket success" << endl;
	}
	//3.绑定
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(TCP_PORT);
	addr.sin_addr.S_un.S_addr = ADDR_ANY;
	err = bind(m_sock,(sockaddr*)&addr,sizeof(addr));
	if (SOCKET_ERROR==err)
	{
		cout << "bind error" << WSAGetLastError() << endl;
		return false;
	}
	else
	{
		cout << "bind success" << endl;
	}
	//4.监听
	err = listen(m_sock, TCP_LISTEN_MAX);
	if (SOCKET_ERROR==err)
	{
		cout << "listen error" << WSAGetLastError() << endl;
		return false;
	}
	else
	{
		cout << "listen success" << endl;
	}
	//5.创建一个接受连接的线程
	m_handle = (HANDLE)_beginthreadex(nullptr,0,&acceptThread,this,0,nullptr);
	return true;
}

//接受连接的线程（循环接受连接）
unsigned __stdcall TcpServer::acceptThread(void* lpVoid)
{
	TcpServer* pThis = (TcpServer*)lpVoid;
	SOCKET sock = INVALID_SOCKET;
	sockaddr_in addrClient = {};
	int sizeAddr = sizeof(addrClient);
	HANDLE handle = nullptr;
	//保存线程id
	unsigned int threadId = 0;

	while (pThis->m_bRunning)
	{
		//接受连接
		sock = accept(pThis->m_sock, (sockaddr*)&addrClient, &sizeAddr);
		if (INVALID_SOCKET == sock)
		{
			cout << "accept error:" << WSAGetLastError() << endl;
		}
		else {
			//接受连接成功,打印客户端的ip地址
			cout << "client ip:" << inet_ntoa(addrClient.sin_addr) << endl;
			//给连接成功的客户端创建一个接受数据的线程
			handle = (HANDLE)_beginthreadex(nullptr, 0, &recvThread, pThis, 0, &threadId);
			//保存线程句柄
			if (handle)
			{
				pThis->m_listHandle.push_back(handle);
			}


			//保存连接成功的客户端的socket和线程id
			pThis->m_mapThreadIdToSocket[threadId] = sock;
		}

	}
	return 1;
}
//接收数据的线程函数（调用recvData()）
unsigned __stdcall TcpServer::recvThread(void* lpVoid)
{
	TcpServer* pThis = (TcpServer*)lpVoid;
	pThis->recvData();
	return 1;
}


//关闭网络（关闭套接字，卸载库，回收线程资源）
void TcpServer::unInitNet()
{
	//1.关闭套接字
	if (m_sock&&INVALID_SOCKET!=m_sock)
	{
		closesocket(m_sock);
	}
	//2.卸载库
	WSACleanup();
	//3.回收线程资源
	m_bRunning = false;
	if (m_handle)
	{
		//1.结束线程工作
		m_bRunning = false;
		//等一会判断线程是否退出循环
		if (WAIT_TIMEOUT == WaitForSingleObject(m_handle, 5000))
		{
			TerminateThread(m_handle, -1);
		}
		//2.关闭句柄
		CloseHandle(m_handle);
		m_handle = nullptr;
	}

}
//接收数据
void TcpServer::recvData()
{
	//休眠5秒（给创建recvThread线程的代码把socket保存到map中一点时间）
	Sleep(5);
	//取出当前线程对用的socket
	//获取线程
	unsigned int threadId = GetCurrentThreadId();
	//根据线程id获取socket
	SOCKET sock = INVALID_SOCKET;
	if (m_mapThreadIdToSocket.find(threadId) != m_mapThreadIdToSocket.end())
	{
		sock = m_mapThreadIdToSocket[threadId];
	}
	else {
		//map中没有保存当前线程的socket
		cout << "TcpServer::recvData socket error" << endl;
		return;
	}
	//记录一个包中累计接收到的数据的大小
	int nOffset = 0;
	int nRecvNum = 0;
	//保存数据长度
	int packLen = 0;
	while (m_bRunning)
	{
		//offset清零
		nOffset = 0;
		//1.接收数据长度
		nRecvNum = recv(sock, (char*)&packLen, sizeof(int), 0);
		if (nRecvNum > 0)
		{
			//2.按照数据长度packlen申请空间
			char* pPack = new char[packLen];
			//3.循环接一个包的收到数据内容
			while (packLen > 0)//循环退出的条件是剩余空间大小为0，packLen记录剩余空间的大小
			{
				nRecvNum = recv(sock, pPack + nOffset, packLen, 0);
				if (nRecvNum > 0)
				{
					//成功接收一个包的一部分数据
					packLen -= nRecvNum;
					nOffset += nRecvNum;

				}
				else
				{
					cout << "TcpServer::recvData error" << WSAGetLastError() << endl;
					break;
				}
			}
			//TODO:空间写满，接收一个包的数据内容成功，把数据的空间地址传给中介者类
			m_pMediator->transmitData(pPack, nOffset, sock);

		}
		else
		{
			cout << "TcpServer::recvData error" << WSAGetLastError() << endl;
			break;
		}

	}
}
//发送数据
bool TcpServer::sendData(char* data, int len, unsigned long to)
{
	//1.判断传入参数是否合法
	if (!data || len < 1)
	{
		cout << " TcpServer::sendData paramater error" << endl;
		return false;
	}
	//2.先发数据长度len
	int nSendNum = send(to, (char*)&len, sizeof(int), 0);
	if (SOCKET_ERROR == nSendNum)
	{
		cout << "TcpServer::sendData  error" << WSAGetLastError() << endl;
		return false;
	}
	//3.再发数据内容data
	nSendNum = send(to, data, len, 0);
	if (SOCKET_ERROR == nSendNum)
	{
		cout << "TcpServer::sendData  error" << WSAGetLastError() << endl;
		return false;
	}
	return true;
}