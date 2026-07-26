#include"UdpMediator.h"
#include"../net/Udp.h"

UdpMediator::UdpMediator() {
	m_pNet = new Udp(this);

}
UdpMediator::~UdpMediator() {
	if (m_pNet)
	{
		delete m_pNet;
		m_pNet = nullptr;
	}
}

//打开网络
bool UdpMediator::openNet() {
	return m_pNet->initNet();
}
//转发数据
void UdpMediator::transmitData(char* data, int len, unsigned long from) {
	//测试代码
	cout << " UdpMediator::transmitData:" << data << endl;
}
//发送数据
bool UdpMediator::sendData(char* data, int len, unsigned long to)
{
	return m_pNet->sendData(data,len,to);
}
//关闭网络
void UdpMediator::closeNet()
{
	m_pNet->unInitNet();
}