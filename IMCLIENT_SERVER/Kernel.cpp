#include "Kernel.h"
#include"mediator/TcpServerMediator.h"


//静态成员变量初始化
Kernel* Kernel::pKernel=nullptr;
Kernel::Kernel():m_pMediator(nullptr){
	pKernel = this;//因为已经在IMServer中new了
	m_pMediator = new TcpServerMediator;

}
Kernel::~Kernel(){
	if (m_pMediator)
	{
		delete m_pMediator;
		m_pMediator = nullptr;

	}
}
//初始化函数指针数组
void  Kernel::SetArrayFun()
{
	cout << __func__ << endl;
	//初始化数组
	memset(m_arrFun,0,sizeof(m_arrFun));

	//把函数地址存到数组里
	m_arrFun[DEF_REGISTER_RQ - DEF_BASE_PACKAGETYPE] = &Kernel::dealRegisterRq;
	m_arrFun[DEF_LOGIN_RQ - DEF_BASE_PACKAGETYPE] = &Kernel::dealLoginRq;
	m_arrFun[DEF_FRIEND_OFFLINE - DEF_BASE_PACKAGETYPE] = &Kernel::dealOfflineRq;
	m_arrFun[DEF_CHATMSG_RQ - DEF_BASE_PACKAGETYPE] = &Kernel::dealChatRq;
	m_arrFun[DEF_ADD_FRIEND_RQ - DEF_BASE_PACKAGETYPE] = &Kernel::dealAddFriendRq;
	m_arrFun[DEF_ADD_FRIEND_RS - DEF_BASE_PACKAGETYPE] = &Kernel::dealAddFriendRs;
	m_arrFun[DEF_HEARTBEAT_RQ - DEF_BASE_PACKAGETYPE] = &Kernel::dealHeartbeatRq;


}
//处理心跳请求
void Kernel::dealHeartbeatRq(char* data, int len, unsigned long from)
{
	PROT_HEARTBEAT_RQ* rq = (PROT_HEARTBEAT_RQ*)data;
	//记录该用户最近一次心跳的时间
	m_mapIdToLastHeartbeat[rq->userId] = time(nullptr);
	//给客户端回复心跳包
	PROT_HEARTBEAT_RS rs(rq->userId);
	m_pMediator->sendData((char*)&rs, sizeof(rs), from);
}
//打开服务器
bool Kernel::startServer(){
	SetArrayFun();
	//打开网络
	if (!m_pMediator->openNet())
	{
		cout << "打开网络失败" << endl;
	}
	//TODO：连接数据库
	char ip[] = "127.0.0.1";
	char host[] = "root";
	char pass[] = "666000";
	char db[] = "20260406im";
	if (m_sql.ConnectMySql(ip,host,pass,db))
	{
		cout << "打开数据库成功" << endl;
	}
	else
	{
		cout << "打开数据库失败" << endl;
		return false;
	}
	return true;
}
//关闭服务器
void Kernel::closeServer() {
	//关闭网络
	m_pMediator->closeNet();
	//TODO：断开数据库的连接
	m_sql.DisConnect();
}

//处理接收客户端的数据(根据packageType调用对应的结构体)
void Kernel::dealData(char* data, int len, unsigned long from)
{
	cout << __func__<<endl;
	////测试代码：打印接收到的数据，给客户端回一条消息
	//cout << " TcpServerMediator::transmitData:" << data << endl;
	//char s[] = "jadijsais";
	//m_pMediator->sendData(s, sizeof(s), from);
	
	//取出Type值
	packageType type = *(packageType*)data;
	//根据type值计算数组下标
	int index = type - DEF_BASE_PACKAGETYPE;
	//判断数组下标是否在有效范围内
	if (index>=0&&index< PROT_BASE_COUNT)
	{
		//根据数组下标取出处理函数地址
		PFUN p = m_arrFun[index];
		//判断指针是否为空
		if (p)
		{
			//调用函数
			(this->*p)(data, len, from);
		}
		else
		{
			cout << "Kernel::dealDat type2:" << type << endl;

		}
	}
	else
	{
		cout << "Kernel::dealDat type1:" << type<<endl;
	}
	//释放空间
	if (data)
	{
		delete[]data;
		data = nullptr;
	}
}

//处理注册请求
void Kernel::dealRegisterRq(char* data, int len, unsigned long from)
{
	cout << __func__;
	PROT_REGISTER_INFO_RQ* rq = (PROT_REGISTER_INFO_RQ*)data;
	//打印收到的数据
	cout << " rq->name:" << rq->name << ", rq->tel:" << rq->tel << ",rq->pass:" << rq->pass << endl;

	//连接数据库根据电话查询电话是否存在
	list<string> lstStr;
	char sqlBuf[1024] = "";
	sprintf_s(sqlBuf, "select tel from t_user where tel='%s';", rq->tel);

	if (!m_sql.SelectMySql(sqlBuf,1, lstStr))
	{
		//sql写错了才会失败，打印日志，把sql拷贝到workBench中执行
		cout << "查询数据库失败"<<sqlBuf << endl;
		return ;
	}

	PROT_REGISTER_INFO_RS rs;

	//判断查询结果是否为空
	if (0!=lstStr.size())
	{
		//如果查询结果不为空，电话号码已被注册，注册失败
		rs.result = DEF_REGISTER_TEL_EXISTS;
	}
	else
	{
		//查询结果为空，说明电话号码未被注册
		//连接数据库根据昵称查询昵称
		sprintf_s(sqlBuf,"select name from t_user where name='%s';",rq->name);
		if (!m_sql.SelectMySql(sqlBuf,1,lstStr))
		{
			//sql写错了才会失败，打印日志，把sql拷贝到workBench中执行
			cout << "查询数据库失败" << sqlBuf << endl;
			return;
		}

		//判断查询结果是否为空
		if (0!=lstStr.size())
		{
			//如果查询结果不为空，昵称已被注册，注册失败
			rs.result = DEF_REGISTER_NAME_EXISTS;
		}
		else
		{
			//查询结果为空，说明昵称未被注册，开始注册(把信息写入数据库)
			sprintf_s(sqlBuf,"insert into t_user(name,tel,pass,feeling,iconid)values('%s','%s','%s','天天开心',15);",
				rq->name,rq->tel,rq->pass);
			if (!m_sql.UpdateMySql(sqlBuf))
			{
				cout << "插入数据库失败:"<<sqlBuf<<endl;
				return;
			}
			//注册成功
			rs.result = DEF_REGISTER_SUC;
		}
	}

	//给客户端的回复注册结果
	m_pMediator->sendData((char*)&rs,sizeof(rs),from);
}
//处理登录请求
void Kernel::dealLoginRq(char* data, int len, unsigned long from)
{
	cout << __func__;
	PROT_LOGIN_RQ* rq = (PROT_LOGIN_RQ*)data;
	cout <<" rq->tel:" << rq->tel << ",rq->pass:" << rq->pass << endl;

	//连接数据库根据电话查询对应用户id
	list<string>lstStr;
	char sqlBuf[1024] = "";
	sprintf_s(sqlBuf,"select pass,id from t_user where tel ='%s';",rq->tel);
	if (!m_sql.SelectMySql(sqlBuf,2,lstStr))
	{
		cout << "查询数据库失败：" << sqlBuf << endl;
		return;
	}

	PROT_LOGIN_RS rs;

	//判断查询结果是否为空
	if (0 == lstStr.size())
	{
		//查询结果为空，说明电话号码未被注册，登录失败DEF_LOGIN_NOT_EXIST
		rs.result = DEF_LOGIN_NOT_EXIST;

	}
	else
	{
		//查询结果不为空，从查询结果list取出密码和id
		string pass = lstStr.front();
		lstStr.pop_front();
		int id = stoi(lstStr.front());
		lstStr.pop_front();

		//比较注册的密码和输入的密码是否相同
		if (pass==rq->pass)
		{
			//密码相同，登录成功DEF_LOGIN_SUC
			rs.result = DEF_LOGIN_SUC;
			rs.userId = id;
			//保存在线用户的id和socket
			m_mapIdToSocket[id] = from;
			m_pMediator->sendData((char*)&rs, sizeof(rs), from);
			//根据自己的id查询自己和好友信息
			sendUserInfoAndFriend(id);
			
		}
		else
		{
			//密码不相同，登录失败，返回结果DEF_LOGIN_PASS_ERR
			rs.result = DEF_LOGIN_PASS_ERR;
			//给客户端回复登录结果
			m_pMediator->sendData((char*)&rs, sizeof(rs), from);
		}
	}


	
}

//根据自己的id查询自己和好友信息
void Kernel::sendUserInfoAndFriend(int userId)
{
	cout << __func__ << endl;
	//1.根据自己的id查询自己的信息
	PROT_FRIEND_INFO userInfo;
	getInfoById(userId, &userInfo);
	//2.把自己的信息回复给客户端
	if (m_mapIdToSocket.count(userId)>0)
	{
		m_pMediator->sendData((char*)&userInfo,sizeof(userInfo),m_mapIdToSocket[userId]);

	}
	//3.根据自己的id查询好友id列表
	list<string>lstStr;
	char sqlBuf[1024] = "";
	sprintf_s(sqlBuf,"select idB from t_friend where idA=%d;",userId);
	if (!m_sql.SelectMySql(sqlBuf,1,lstStr))
	{
		cout << "查询数据库失败：" << sqlBuf << endl;
		return;
	}

	//4.遍历好友id列表
	int friendId = 0;
	PROT_FRIEND_INFO friendInfo;

	while (lstStr.size()>0/*好友id列表不为空*/)
	{
		//取出一个好友的id
		friendId = stoi(lstStr.front());
		//删除一个元素
		lstStr.pop_front();
		//根据好友的id查询好友的信息
		getInfoById(friendId,&friendInfo);
		//把好友的信息发给自己
		if (m_mapIdToSocket.count(userId)>0)
		{
			m_pMediator->sendData((char*)&friendInfo,sizeof(friendInfo),m_mapIdToSocket[userId]);
		}

		//判断好友是否在线，把自己的信息发给好友
		if (m_mapIdToSocket.count(friendId)>0)
		{
			m_pMediator->sendData((char*)&userInfo,sizeof(userInfo),m_mapIdToSocket[friendId]);
		}

	}
}
//根据用户id查询用户信息
void Kernel::getInfoById(int id, PROT_FRIEND_INFO* info)
{
	cout << __func__ <<",id:" << id << endl;
	info->userId = id;
	//判断用户状态
	if (m_mapIdToSocket.count(id)>0)
	{
		//在线
		info->status = DEF_STATUS_ONLINE;
	}
	else
	{
		info->status = DEF_STATUS_OFFLINE;
	}
	//连接数据库根据用户id查询用户的昵称，签名，头像id
	list<string>lstStr;
	char sqlBuf[1024] = "";
	sprintf_s(sqlBuf,"select name,feeling,iconid from t_user where id=%d;",id);
	if (!m_sql.SelectMySql(sqlBuf,3,lstStr))
	{
		cout<< "查询数据库失败：" << sqlBuf << endl;
		return;
	}
	//从list取出查询结果
	if (3==lstStr.size())
	{
		//取出昵称，删除list中的数据
		strcpy_s(info->name,sizeof(info->name),lstStr.front().c_str());
		lstStr.pop_front();
		//取出签名，删除list中的数据
		strcpy_s(info->feeling, sizeof(info->feeling), lstStr.front().c_str());
		lstStr.pop_front();
		//取出头像id，删除list中的数据
		info->iconId = stoi(lstStr.front());
		lstStr.pop_front();
	}
	else
	{
		cout << "根据用户id查询用户的昵称，签名，头像id失败:" <<sqlBuf<< endl;
	}

}

//处理下线请求
void Kernel::dealOfflineRq(char* data, int len, unsigned long from)
{
	cout << __func__;
	PROT_FRIEND_OFFLINE* rq = (PROT_FRIEND_OFFLINE*)data;
	//1.通知自己的在线好友，自己下线了
	//1.1根据用户的id查询好友id列表
	list<string>lstStr;
	char sqlBuf[1024] = "";
	sprintf_s(sqlBuf,"select idB from t_friend where idA=%d;",rq->myid);
	if (!m_sql.SelectMySql(sqlBuf,1,lstStr))
	{
		cout << "查询数据库失败：" << sqlBuf << endl;
		return;
	}
	//1.2遍历好友列表
	int friendId = 0;
	while (lstStr.size()>0)
	{
		//1.3取出一个好友id
		friendId = stoi(lstStr.front());
		//1.4删除一个元素
		lstStr.pop_front();
		//1.5判断好友是否在线，在线就把下线请求转发给好友
		if (m_mapIdToSocket.count(friendId)>0)
		{
			m_pMediator->sendData(data,len,m_mapIdToSocket[friendId]);
		}
	
	}
	//2.清理下线用户的资源
	//在map中查找下线用户的存储节点
	auto ite = m_mapIdToSocket.find(rq->myid);
	if (ite!=m_mapIdToSocket.end())
	{//判断是否找到
		//关闭当前用户的socket
		closesocket(ite->second);

		//把无效节点从map移除
		m_mapIdToSocket.erase(ite);
	}

}
//处理聊天请求
void Kernel::dealChatRq(char* data, int len, unsigned long from)
{
	cout << __func__;
	PROT_CHATMSG_RQ* rq = (PROT_CHATMSG_RQ*)data;

	//判断好友是否在线
	if (m_mapIdToSocket.count(rq->friendId)>0)
	{
		//好友在线，就把聊天请求转发给好友
		m_pMediator->sendData(data,len,m_mapIdToSocket[rq->friendId]);
	}
	else
	{
		//好友不在线，就给客户端A回复发送失败，B不在线
		PROT_CHATMSG_RS rs;
		rs.result = DEF_CHATMSG_FAIL;
		rs.fromid = rq->friendId;
		rs.destid = rq->myid;
		m_pMediator->sendData((char*)&rs,sizeof(rs),from);
	}
}
//处理添加好友请求
void Kernel::dealAddFriendRq(char* data, int len, unsigned long from)
{
	cout << __func__;
	PROT_ADD_FRIEND_RQ* rq = (PROT_ADD_FRIEND_RQ*)data;

	//1.根据好友昵称查询好友id
	list<string> lstStr;//装查询结果
	char sql[1024] = "";//装sql语句
	sprintf_s(sql, "select id from t_user where name='%s';", rq->friendname);
	if (!m_sql.SelectMySql(sql, 1, lstStr))
	{
		cout << "查询数据库失败 " << sql << endl;
		return;
	}

	//2.判断查询结果是否为空
	if (0 == lstStr.size())
	{
		//3.没有这个用户（用户名不存在），添加好友失败，DEF_ADD_FRIEND_NOTEXIST
		PROT_ADD_FRIEND_RS rs(rq->myid, 0, DEF_ADD_FRIEND_NOTEXIT);
		strcpy_s(rs.fromname, sizeof(rs.fromname), rq->friendname);

		//把添加结果回复给发起添加的客户端
		m_pMediator->sendData((char*)&rs, sizeof(rs), from);

		/*PROT_ADD_FRIEND_RS rs;
		rs.fromid = rq->myid;
		rs.destid = 0;
		rs.result = DEF_ADD_FRIEND_NOTEXIT;
		strcpy_s(rs.fromname,sizeof(rs.fromname),rq->friendname);
		m_pMediator->sendData((char*)&rs, sizeof(rs), from);*/

	}
	else
	{
		//4.取出好友id
		int friendId = stoi(lstStr.front());
		lstStr.pop_front();
		//5.判断好友是否在线
		if (m_mapIdToSocket.count(friendId) > 0)
		{
			//6.好友在线，把添加好友请求转发给好友
			m_pMediator->sendData(data, len, m_mapIdToSocket[friendId]);
		}
		else
		{
			//7.好友不在线，添加好友失败，DEF_ADD_FRIEND_OFFLINE
			PROT_ADD_FRIEND_RS rs(rq->myid, friendId, DEF_ADD_FRIEND_OFFLINE);
			strcpy_s(rs.fromname, sizeof(rs.fromname), rq->friendname);

			//把添加结果回复给发起添加的客户端
			m_pMediator->sendData((char*)&rs, sizeof(rs), from);
		}
	}
}

//处理添加好友回复
void Kernel::dealAddFriendRs(char* data, int len, unsigned long from)
{
	cout << __func__;
	PROT_ADD_FRIEND_RS* rs = (PROT_ADD_FRIEND_RS*)data;
	//1.判断对方是否同意
	if (DEF_ADD_FRIEND_ACCEPT == rs->result)
	{
		//2.如果同意，把好友关系写入数据库
		char sql[1024] = "";//装sql语句
		sprintf_s(sql, "insert into t_friend values(%d,%d);", rs->destid, rs->fromid);
		if (!m_sql.UpdateMySql(sql))
		{
			cout << "插入数据库失败 " << sql << endl;
			return;
		}
		sprintf_s(sql, "insert into t_friend values(%d,%d);", rs->fromid, rs->destid);
		if (!m_sql.UpdateMySql(sql))
		{
			cout << "插入数据库失败 " << sql << endl;
			return;
		}
		//3.刷新双方好友列表
		sendUserInfoAndFriend(rs->destid);
	}
	//4.把添加结果回复客户端
	if (m_mapIdToSocket.count(rs->destid))
	{
		m_pMediator->sendData(data, len, m_mapIdToSocket[rs->destid]);

	}
	else
	{
		cout << "A客户端没有收到添加好友的回复" << rs->destid << endl;
	}
}
