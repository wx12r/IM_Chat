#include"Udp.h"
#include"../mediator/UdpMediator.h"
Udp::Udp(INetMediator* p ) {
	m_pMediator =p;
}
Udp::~Udp() {}

//初始化网络（加载库，创建套接字，绑定IP和端口号）
bool Udp::initNet(){
	WORD version = MAKEWORD(2, 2);
	WSADATA data = {};
	int err = WSAStartup(version, &data);
	if (0 != err)
	{
		cout << "WSAStartup fail" << endl;
		return false;
	}
	if (2 != HIBYTE(data.wVersion) || 2 != LOBYTE(data.wVersion))
	{
		cout << "WSAStartup version fail" << endl;
		return false;
	}
	else {
		cout << "WSAStartup success" << endl;
	}
	//2.创建套接字
	m_sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (INVALID_SOCKET == m_sock)
	{
		cout << "socket error" << endl;
		return false;
	}
	else {
		cout << "socket success" << endl;
	}

	//3.绑定IP和端口号
	
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	//魔鬼数字：给代码后期阅读和维护带来非常大的困难，把数字定义成宏
	addr.sin_port = htons(UDP_PORT);
	addr.sin_addr.S_un.S_addr = ADDR_ANY;
	err = bind(m_sock, (sockaddr*)&addr, sizeof(addr));
	if (SOCKET_ERROR == err)
	{
		cout << "bind error" << WSAGetLastError() << endl;
		return false;

	}
	else {
		cout << "bind success" << endl;
	}
	
	//4.创建接收数据的线程
	m_handle=(HANDLE)_beginthreadex(nullptr,0, &recvThread,this,0,nullptr);

	return true;

}
//接收数据的线程函数(调用recvData函数)
unsigned __stdcall Udp::recvThread (void* lpVoid)
{
	Udp* pThis = (Udp*)lpVoid;
	pThis->recvData();
	return 1;
}

//关闭网络（关闭套接字，卸载库）
void Udp::unInitNet(){

	//1.关闭套接字
	if (m_sock && INVALID_SOCKET != m_sock)
	{
		closesocket(m_sock);
	}
	//2.卸载库
	WSACleanup();
	//3.回收线程资源
	if (m_handle)
	{
		//1.结束线程工作
		m_bRunning = false;
		//等一会判断线程是否退出循环
		if (WAIT_TIMEOUT==WaitForSingleObject(m_handle,5000))
		{
			//强制杀死线程
			TerminateThread(m_handle,-1);
		}
		//2.关闭句柄
		CloseHandle(m_handle);
		m_handle = nullptr;
	}

}
//接收数据
void Udp::recvData(){
	char recvBuf[4096] = "";
	int nRecvNum = 0;
	sockaddr_in addrfrom = {};
	int addrsize = sizeof(addrfrom);
	//循环接收数据
	while (m_bRunning)
	{
		nRecvNum = recvfrom(m_sock,recvBuf,sizeof(recvBuf),0,(sockaddr*)&addrfrom,&addrsize);
		if (nRecvNum>0)
		{
			//接收数据成功
			//按照数据的长度申请新空间
			char* packBuf = new char[nRecvNum];
			//把接收到的数据拷贝到新空间中
			memcpy(packBuf,recvBuf,nRecvNum);
			
			//TOdo：把接收到的数据传给中介者类transmitData(新空间在Kernel类中回收)
			m_pMediator->transmitData(packBuf,nRecvNum,addrfrom.sin_addr.S_un.S_addr);
		}
		else
		{
			cout << "Udp::recvData error" << WSAGetLastError() << endl;
			break;
		}
	}
}
//发送数据
bool Udp::sendData(char* data, int len, unsigned long to){
	//1.校验传入参数是否合法
	if (!data || len <= 0)
	{
		cout << " UdpNet::sendData paramater error" << endl;
		return false;
	}
	//2.发送数据
	sockaddr_in addrTo = {};
	addrTo.sin_family = AF_INET;
	addrTo.sin_port = htons(UDP_PORT);
	addrTo.sin_addr.S_un.S_addr = to;
	int nSendNum = sendto(m_sock, data, len, 0, (sockaddr*)&addrTo, sizeof(addrTo));
	if (SOCKET_ERROR == nSendNum)
	{
		cout << "sendto error:" << WSAGetLastError() << endl;
		return false;
	}
	return true;
}