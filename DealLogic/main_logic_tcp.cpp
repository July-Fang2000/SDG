#include "main_logic_tcp.h"
#include "..\DealFile\ini_helper.h"
#include "import_dll_class.h"
#include "..\DealCommon\path_define_file.h"
#include "..\DealFile\mysql_helper.h"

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
			m_strTrainSerialNumber = strDataList[1];
			m_strTrainNumber = strDataList[2];
			m_strControlFlag = strDataList[3];
			runImageLogic();
			break;
		case 2:
			//其他信息
			break;
		}
	}
}

void MainLogicTcp::runImageLogic()
{
	QString strTemp = QStringLiteral("真实流水号：") + m_strTrainSerialNumber + QStringLiteral("，") + 
		QStringLiteral("车号：") + m_strTrainNumber + QStringLiteral("，") + QStringLiteral("主控端号：") + 
		m_strControlFlag + QStringLiteral("，") + QStringLiteral("启动算法。");
	emit mainLogicSendMsg(strTemp, 0);
	QVector<float> resultData(20, -1000);
	startAlgorithm(m_strTrainSerialNumber, resultData);
}

void MainLogicTcp::startAlgorithm(QString strTrainNumber, QVector<float> &resultData)
{
	IniHelper *iniHelper = ImportDllClass::GetInstance()->m_pIniHelper;
	QString strRootPath = iniHelper->readIniStr("system", "image_root_path", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
	QString strImagePath = strRootPath + strTrainNumber + "\\IMG\\";
	strImagePath.replace("/", "\\");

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

	dataIntegrateAndImageShow(strTrainNumber, resultData);

	writeDataToDatabase(resultData);

}

void MainLogicTcp::simulateTrigger(QString strTrainNumber)
{
	m_strTrainSerialNumber = strTrainNumber;
	m_strTrainNumber = "098099";
	m_strControlFlag = "0";
	emit mainLogicSendTrainNum(strTrainNumber);
	QString strTemp = QStringLiteral("模拟流水号：") + m_strTrainSerialNumber + QStringLiteral("，") +
		QStringLiteral("车号：098099，主控端号：0，启动算法。");
	emit mainLogicSendMsg(strTemp, 0);
	QVector<float> resultData(20, -1000);
	strTrainNumber = "simulate\\" + strTrainNumber;
	startAlgorithm(strTrainNumber, resultData);
}

void MainLogicTcp::dataIntegrateAndImageShow(QString strTrainNumber, QVector<float> &resultData)
{

#pragma region 将碳滑板厚度小的数值放在前面，方便后续进行数据处理

	if (resultData[0] > resultData[1])
	{
		float temp = 0;
		temp = resultData[0];
		resultData[0] = resultData[1];
		resultData[1] = temp;
	}

	if (resultData[5] > resultData[6])
	{
		float temp = 0;
		temp = resultData[5];
		resultData[5] = resultData[6];
		resultData[6] = temp;
	}

	if (resultData[10] > resultData[11])
	{
		float temp = 0;
		temp = resultData[10];
		resultData[10] = resultData[11];
		resultData[11] = temp;
	}

	if (resultData[15] > resultData[16])
	{
		float temp = 0;
		temp = resultData[15];
		resultData[15] = resultData[16];
		resultData[16] = temp;
	}
#pragma endregion

#pragma region 将数据打印在窗口
	emit mainLogicSendMsg(QStringLiteral("*************MP1_FRONT************"), 0);
	emit mainLogicSendMsg(QStringLiteral("碳滑板最小厚度：") + QString::number(resultData[0],'f',2), 0);
	emit mainLogicSendMsg(QStringLiteral("中  心  偏  移：") + QString::number(resultData[2], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[3] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[4] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
	emit mainLogicSendMsg(QStringLiteral("*************MP1_BACK*************"), 0);
	emit mainLogicSendMsg(QStringLiteral("碳滑板最小厚度：") + QString::number(resultData[5], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("中  心  偏  移：") + QString::number(resultData[7], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[8] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[9] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
	emit mainLogicSendMsg(QStringLiteral("*************MP2_FRONT************"), 0);
	emit mainLogicSendMsg(QStringLiteral("碳滑板最小厚度：") + QString::number(resultData[10], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("中  心  偏  移：") + QString::number(resultData[12], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[13] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[14] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
	emit mainLogicSendMsg(QStringLiteral("*************MP2_BACK*************"), 0);
	emit mainLogicSendMsg(QStringLiteral("碳滑板最小厚度：") + QString::number(resultData[15], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("中  心  偏  移：") + QString::number(resultData[17], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[18] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[19] == 0 ? QStringLiteral("正常") : QStringLiteral("异常")), 0);
#pragma endregion

#pragma region 显示图像
	IniHelper *iniHelper = ImportDllClass::GetInstance()->m_pIniHelper;
	QString strRootPath = iniHelper->readIniStr("system", "image_root_path", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
	QString strImagePath = strRootPath + strTrainNumber + "\\RES\\";
	strImagePath.replace("/", "\\");

	QString strFrontLeft0 = strImagePath + "0\\front_left.jpg";
	QString strFrontRight0 = strImagePath + "0\\front_right.jpg";
	QString strFrontCenter0 = strImagePath + "0\\front_center.jpg";
	QString strBackLeft0 = strImagePath + "0\\back_left.jpg";
	QString strBackRight0 = strImagePath + "0\\back_right.jpg";
	QString strBackCenter0 = strImagePath + "0\\back_center.jpg";


	QString strFrontLeft1 = strImagePath + "1\\front_left.jpg";
	QString strFrontRight1 = strImagePath + "1\\front_right.jpg";
	QString strFrontCenter1 = strImagePath + "1\\front_center.jpg";
	QString strBackLeft1 = strImagePath + "1\\back_left.jpg";
	QString strBackRight1 = strImagePath + "1\\back_right.jpg";
	QString strBackCenter1 = strImagePath + "1\\back_center.jpg";

	mainLogicShowImage(strFrontCenter0, strFrontLeft0, strFrontRight0, 1);
	mainLogicShowImage(strBackCenter0, strBackLeft0, strBackRight0, 2);
	mainLogicShowImage(strFrontCenter1, strFrontLeft1, strFrontRight1, 3);
	mainLogicShowImage(strBackCenter1, strBackLeft1, strBackRight1, 4);

#pragma endregion

}

void MainLogicTcp::writeDataToDatabase(QVector<float> resultData)
{
	MySqlHelper *mysqlHelper = ImportDllClass::GetInstance()->m_pMySqlHelper;
	if (mysqlHelper->openSql())
	{
		emit mainLogicSendMsg(QStringLiteral("数据库打开成功！"), 0);
		QStringList key, value;
		key << "train_id" << "train_station" << "train_direction" << "mh_min" << "zxmax_value"
			<< "tempmax_value" << "yj_flag" << "train_status" << "train_video"<<"train_data";
		value << m_strTrainNumber << QStringLiteral("南站") << m_strControlFlag << "35" << "35" << "35" << "0" << "0" << "123456" << "123";
		if (mysqlHelper->writeSqlData("train_info", key, value))
		{
			emit mainLogicSendMsg(QStringLiteral("train_info数据表写入成功！"), 0);
			QString m_strTrainOnlyID = "";
			mysqlHelper->readSqlValue("train_onlyid", m_strTrainOnlyID);
			if ("" == m_strTrainOnlyID)
			{
				emit mainLogicSendMsg(QStringLiteral("train_onlyid读取失败！"), 1);
			}

		}
		else
		{
			emit mainLogicSendMsg(QStringLiteral("train_info数据表写入失败！"), 1);
		}


		if (mysqlHelper->closeSql())
		{
			emit mainLogicSendMsg(QStringLiteral("数据库关闭！"), 0);
		}
		else
		{
			emit mainLogicSendMsg(QStringLiteral("数据库关闭失败！"), 1);
		}
	}
	else
	{
		emit mainLogicSendMsg(QStringLiteral("数据库打开失败！"), 1);
	}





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