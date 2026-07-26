#include"TcpClientMediator.h"
#include"../net/TcpClient.h"
#include "../kernel.h"
TcpClientMediator::TcpClientMediator() {
	m_pNet = new TcpClient(this);

}
TcpClientMediator::~TcpClientMediator() {
	if (m_pNet)
	{
		delete m_pNet;
		m_pNet = nullptr;
	}
}

//打开网络
bool TcpClientMediator::openNet() {
	return m_pNet->initNet();
}
//转发数据
//data:要转发的数据是什么
//len：转发的数据的长度
//from：数据从哪来，UDP：IP TCP：socket
void TcpClientMediator::transmitData(char* data, int len, unsigned long from) {
	if (Kernel::pKernel)
	{
		emit Kernel::pKernel->signals_sendDataTpClient(data, len, from);
	}
	else
	{
		cout << "TcpClientMediator::transmitData error: Kernel::pKernel is null" << endl;
		delete[] data;
	}
}
//发送数据
//data:要发送的数据是什么
//len：发送的数据的长度
//to：数据发给谁，UDP：IP TCP：socket
bool TcpClientMediator::sendData(char* data, int len, unsigned long to) {
	return m_pNet->sendData(data,len,to);
}
//关闭网络
void TcpClientMediator::closeNet()
{
	m_pNet->unInitNet();
}
