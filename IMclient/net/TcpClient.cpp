#include"TcpClient.h"
#include"../mediator/TcpClientMediator.h"

TcpClient::TcpClient(INetMediator* p) {
	m_pMediator = p;

}
TcpClient::~TcpClient() {}

//初始化网络(加载库，创建TCP套接字，连接服务端、创建接收数据的线程)
bool TcpClient::initNet()
{
	//1.加载库
	WORD version = MAKEWORD(2,2);
	WSADATA data = {};
	int err = WSAStartup(version,&data);
	if (0!=err)
	{
		cout << "WSAStartup fail" << endl;
		return false;
	}
	if (2!=HIBYTE(data.wVersion)||2!=LOBYTE(data.wVersion))
	{
		cout << "WSAStartup version error" << endl;
		return false;
	}
	else {
		cout << "WSAStartup success" << endl;
	}
	//2.创建套接字
	m_sock = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
	if (INVALID_SOCKET==m_sock)
	{
		cout << "socket error" << WSAGetLastError() << endl;
		return false;
	}
	else
	{
		cout << "socket success" << endl;
	}

	//3.连接服务端
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(TCP_PORT);
	addr.sin_addr.S_un.S_addr = inet_addr("127.0.0.1");
	err = connect(m_sock,(sockaddr*)&addr,sizeof(addr));
	if (SOCKET_ERROR==err)
	{
		cout << "connect error" << WSAGetLastError() << endl;
		return false;
	}
	else
	{
		cout << "connect success" << endl;

	}
	//4.创建接收数据的线程
	m_handle =(HANDLE) _beginthreadex(nullptr,0,&recvThread,this,0,nullptr);
	return true;
}

//接收数据的线程函数
unsigned __stdcall TcpClient::recvThread(void* lpVoid)
{
	TcpClient* pThis = (TcpClient*)lpVoid;
	pThis->recvData();
	return 1;
}

//关闭网络(关闭套接字，卸载库，回收线程资源)
void TcpClient::unInitNet()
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
		if (WAIT_TIMEOUT==WaitForSingleObject(m_handle,5000))
		{
			TerminateThread(m_handle,-1);
		}
		//2.关闭句柄
		CloseHandle(m_handle);
		m_handle = nullptr;
	}

}
//接收数据
void TcpClient::recvData()
{
	int nRecvNum = 0;//一次接收数据的长度
	int packSize = 0;//保存数据长度
	int nOffset = 0;//记录一个包中累计接收到的数据的大小
	while (m_bRunning)
	{
		//nOffset清零
		nOffset = 0;
		//1.接收数据长度
		nRecvNum = recv(m_sock,(char*)&packSize,sizeof(int),0);
		if (nRecvNum>0)
		{
			//2.按照数据长度packsize申请空间
			char* packBuf = new char[packSize];
			//3.循环接收一个包的收到的数据内容(因为发送端应用层数据包超过MSS时，会在发送端拆开多个包发送)
			while (packSize>0)
			{
				nRecvNum = recv(m_sock,packBuf+nOffset/*写入空间的起始地址*/,packSize/*空间的剩余长度*/,0);
				if (nRecvNum>0)
				{
					//成功接收到一个包的一部分数据
					packSize -= nRecvNum;
					nOffset += nRecvNum;
				}
				else
				{
					cout << "TcpClient::recvData error 2" << WSAGetLastError() << endl;
					break;
				}
			}
			//TOdo:接收包成功，把数据传给中介者类（接收完数据包的时候，nOffset变成包的长度）
			m_pMediator->transmitData(packBuf,nOffset,m_sock);
		}
		else
		{
			cout << "TcpClient::recvData error 1" << WSAGetLastError() << endl;
			break;
		}
	}

}
//发送数据
bool TcpClient::sendData(char* data, int len, unsigned long to)
{
	//1.校验传入参数是否合法
	if (!data || len <= 0)
	{
		cout << "TcpClient::sendData paramater error" << endl;
		return false;
	}

	//2.先发数据长度len
	int nSendNum = send(m_sock, (char*)&len, sizeof(int), 0);
	if (SOCKET_ERROR == nSendNum)
	{
		cout << "TcpClient::sendData error1" << WSAGetLastError() << endl;
		return false;
	}
	//3.再发数据内容data
	nSendNum = send(m_sock, data, len, 0);
	if (SOCKET_ERROR == nSendNum)
	{
		cout << "TcpClient::sendData error2" << WSAGetLastError() << endl;
		return false;
	}
	return true;
}