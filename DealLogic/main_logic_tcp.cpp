#include "main_logic_tcp.h"
#include "..\DealFile\ini_helper.h"
#include "import_dll_class.h"
#include "..\DealCommon\path_define_file.h"

#include <QThread>
#include <QtConcurrent\QtConcurrent>


MainLogicTcp::MainLogicTcp(QObject *parent): QObject(parent)
{
	m_pTcpClient = NULL;
	m_pAlgorithm = ImportDllClass::GetInstance()->m_pAlgorithmOperateModul;
}

MainLogicTcp::~MainLogicTcp()
{
	if (NULL != m_pTcpClient)
	{
		delete m_pTcpClient;
	}
	m_pTcpClient = NULL;
}

void MainLogicTcp::initialConnection()
{
	try
	{
		IniHelper *inihelper = ImportDllClass::GetInstance()->m_pIniHelper;
		QString m_strServeIP = inihelper->readIniStr("system", "serve_ip", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		emit mainLogicSendMsg(QStringLiteral("服务器地址：") + m_strServeIP, 0);
		int m_nServePort = inihelper->readIniInt("system", "serve_port", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		emit mainLogicSendMsg(QStringLiteral("服务器端口号：") + QString::number(m_nServePort), 0);

		m_pTcpClient = new TcpClient();
		m_pTcpClient->initialParam(m_strServeIP, m_nServePort);

		emit mainLogicSendMsg(QStringLiteral("通讯模块设置成功"), 0);
		connect(m_pTcpClient, SIGNAL(pushSocketData(QByteArray)), this, SLOT(mainLogicRun(QByteArray)));
		connect(m_pTcpClient, SIGNAL(sendStateMsg(QString, int)), this, SIGNAL(mainLogicSendMsg(QString, int)));

	}
	catch (...)
	{
		emit mainLogicSendMsg(QStringLiteral("通讯模块设置失败！"), 1);
	}
}

void MainLogicTcp::mainLogicRun(QByteArray bytes)
{
	if (m_bAllThreadNeadRun)
	{
		QString msg = QString(bytes);
		msg.replace("/*", "");
		if (msg.length()==0)
		{
			return;
		}
		QStringList strDataList = msg.split("+");
		if (strDataList.count() < 3)
		{
			emit mainLogicSendMsg(QStringLiteral("通信数据不全，不启动算法分析！"), 1);
			return;
		}
		else
		{
			if (strDataList[0] == "" || strDataList[1] == "" || strDataList[2] == "")
			{
				emit mainLogicSendMsg(QStringLiteral("通信数据存在空值，不启动算法分析！"), 1);
				return;
			}
		}
		int nFlag = strDataList[0].toInt();
		switch (nFlag)
		{
		case 0:
			//收到设备端发送的来车信号
			break;
		case 1:
			//收到设备端发送的离车信号，1+过车流水号+车号+主控端
			emit mainLogicSendTrainNum(strDataList[1]);
			emit mainLogicSendMsg(QStringLiteral("启动算法进行计算"), 0);
			runImageLogic(strDataList[1], strDataList[3].toInt());

			break;
		case 2:
			//其他信息
			break;
		}
	}
}

void MainLogicTcp::runImageLogic(QString strTrainNumber, int controlStationFlag)
{
	QVector<float> resultData(20, -1000);
	startAlgorithm(strTrainNumber, resultData);

}

void MainLogicTcp::startAlgorithm(QString strTrainNumber, QVector<float> &resultData)
{
	IniHelper *iniHelper = ImportDllClass::GetInstance()->m_pIniHelper;
	QString strRootPath = iniHelper->readIniStr("system", "image_root_path", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
	QString strImagePath = strRootPath + strTrainNumber + "\\IMG\\";

	QString strFrontLeft0   = strImagePath + "0\\front_left.jpg";
	QString strFrontRight0  = strImagePath + "0\\front_right.jpg";
	QString strFrontCenter0 = strImagePath + "0\\front_center.jpg";
	QString strBackLeft0    = strImagePath + "0\\back_left.jpg";
	QString strBackRight0   = strImagePath + "0\\back_right.jpg";
	QString strBackCenter0  = strImagePath + "0\\back_center.jpg";


	QString strFrontLeft1   = strImagePath + "1\\front_left.jpg";
	QString strFrontRight1  = strImagePath + "1\\front_right.jpg";
	QString strFrontCenter1 = strImagePath + "1\\front_center.jpg";
	QString strBackLeft1    = strImagePath + "1\\back_left.jpg";
	QString strBackRight1   = strImagePath + "1\\back_right.jpg";
	QString strBackCenter1  = strImagePath + "1\\back_center.jpg";

	m_pAlgorithm->runAlgorithmCallBack(strFrontLeft0, strFrontRight0, strFrontCenter0, strBackLeft0,
		strBackRight0, strBackCenter0, strFrontLeft1, strFrontRight1, strFrontCenter1, strBackLeft1,
		strBackRight1, strBackCenter1, resultData);

}

void MainLogicTcp::simulateTrigger(QString strTrainNumber)
{
	QVector<float> resultData(20, -1000);
	strTrainNumber = "simulate\\" + strTrainNumber;
	startAlgorithm(strTrainNumber, resultData);
}


MainLogicTcp* MainLogicTcp::_instance = NULL;
DEALLOGIC_EXPORT MainLogicTcp *getMainLogicInstance()
{
	if (NULL == MainLogicTcp::_instance)
	{
		MainLogicTcp::_instance = new MainLogicTcp();
	}
	return MainLogicTcp::_instance;
}