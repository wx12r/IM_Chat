#include"TcpServerMediator.h"
#include"../net/TcpServer.h"
TcpServerMediator::TcpServerMediator(){
	m_pNet = new TcpServer(this);
}
TcpServerMediator::~TcpServerMediator(){
	if (m_pNet)
	{
		delete m_pNet;
		m_pNet = nullptr;
	}
}

//打开网络
bool TcpServerMediator::openNet() {
	return m_pNet->initNet();
}
//转发数据
//data:要转发的数据是什么
//len：转发的数据的长度
//from：数据从哪来，UDP：IP TCP：socket
void TcpServerMediator::transmitData(char* data, int len, unsigned long from) {
	//测试代码：打印接收到的数据，给客户端一个消息
	cout << " TcpServerMediator::transmitData:" << data << endl;
	char s[] = "jadijsais";
	sendData(s, sizeof(s), from);
}
//发送数据
//data:要发送的数据是什么
//len：发送的数据的长度
//to：数据发给谁，UDP：IP TCP：socket
bool TcpServerMediator::sendData(char* data, int len, unsigned long to) {
	return m_pNet->sendData(data, len, to);
}
//关闭网络
void TcpServerMediator::closeNet()
{
	return m_pNet->unInitNet();
}
