#include "main_logic_tcp.h"
#include "import_dll_class.h"
#include "..\DealCommon\path_define_file.h"
#include "..\DealFile\mysql_helper.h"

#include <QThread>
#include <QtConcurrent\QtConcurrent>


MainLogicTcp::MainLogicTcp(QObject *parent): QObject(parent)
{
	m_pNetworkLogic = new NetworkLogic();
	connect(m_pNetworkLogic, SIGNAL(sendHttpsMsg(QString, int)), this, SIGNAL(mainLogicSendMsg(QString, int)));

	m_pTcpServer = NULL;
	m_pAlgorithm = ImportDllClass::GetInstance()->m_pAlgorithmOperateModul;
	iniHelper = ImportDllClass::GetInstance()->m_pIniHelper;
}

MainLogicTcp::~MainLogicTcp()
{
	if (NULL != m_pTcpServer)
	{
		delete m_pTcpServer;
	}
	m_pTcpServer = NULL;
}

void MainLogicTcp::initialConnection()
{
	try
	{
		QString m_strLocalIP = iniHelper->readIniStr("system", "local_ip", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		emit mainLogicSendMsg(QStringLiteral("本地IP：") + m_strLocalIP, 0);
		int m_nLocalPort = iniHelper->readIniInt("system", "local_port", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		emit mainLogicSendMsg(QStringLiteral("本地端口号：") + QString::number(m_nLocalPort), 0);

		m_pTcpServer = new TcpServer();
		m_pTcpServer->initialParam(m_nLocalPort);

		emit mainLogicSendMsg(QStringLiteral("通讯模块设置成功"), 0);
		connect(m_pTcpServer, SIGNAL(pushSocketData(QByteArray)), this, SLOT(mainLogicRun(QByteArray)));
		connect(m_pTcpServer, SIGNAL(sendStateMsg(QString, int)), this, SIGNAL(mainLogicSendMsg(QString, int)));

		m_pTimerFortemperature = new QTimer();
		m_pTimerFortemperature->setInterval(1000);
		connect(m_pTimerFortemperature, &QTimer::timeout, this, &MainLogicTcp::getIRTemperature);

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
			if (strDataList.count() < 5)
			{
				emit mainLogicSendMsg(QStringLiteral("通信数据不全，不启动算法分析！"), 1);
				return;
			}
			//收到设备端发送的离车信号，1+过车流水号+线号+车号+主控端
			emit mainLogicSendTrainNum(strDataList[1]);
			m_strTrainSerialNumber = strDataList[1];
			m_strLineNumber = strDataList[2];
			m_strTrainNumber = strDataList[3];
			m_strControlFlag = strDataList[4];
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
	QString strRootPath = iniHelper->readIniStr("system", "image_root_path", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
	QString strWriteIniPath = strRootPath + m_strTrainSerialNumber + "\\trainDetectInfo.ini";
	iniHelper->writeIni("TrainLeaveInfo", "trainNumber", m_strTrainNumber, strWriteIniPath);

	emit mainLogicSendMsg(strTemp, 0);
	QVector<float> resultData(20, -1000);
	startAlgorithm(m_strTrainSerialNumber, m_strTrainNumber,resultData);
}

void MainLogicTcp::startAlgorithm(QString strSerialNumber, QString strTrainNum,QVector<float> &resultData)
{
	QString strRootPath = iniHelper->readIniStr("system", "image_root_path", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
	QString strImagePath = strRootPath + strSerialNumber + "\\IMG\\";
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
		strBackRight1, strBackCenter1, strTrainNum,resultData);

	dataIntegrateAndImageShow(strSerialNumber, resultData);

	writeDataToDatabase(resultData);

	//准备推送Json数据
	finalResultData.swap(resultData);
	m_pTimerFortemperature->start();
	postTimeClock = QDateTime::currentDateTime();

}

void MainLogicTcp::simulateTrigger(QString strSerialNumber)
{
	QString strRootPath = iniHelper->readIniStr("system", "image_root_path", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");

	m_strTrainSerialNumber = strSerialNumber;
	QString strWriteIniPath = strRootPath + "simulate\\" + m_strTrainSerialNumber + "\\trainDetectInfo.ini";
	m_strTrainNumber = iniHelper->readIniStr("TrainLeaveInfo", "trainNumber", strWriteIniPath);
	if (m_strTrainNumber == "0" || m_strTrainNumber == "")
		m_strTrainNumber = "098099";
	m_strControlFlag = "0";
	//m_strControlFlag = "1";
	emit mainLogicSendTrainNum(strSerialNumber);
	QString strTemp = QStringLiteral("模拟流水号：") + m_strTrainSerialNumber + QStringLiteral("，") +
		QStringLiteral("车号：") + m_strTrainNumber + QStringLiteral("，主控端号：0，启动算法。");

	emit mainLogicSendMsg(strTemp, 0);
	QVector<float> resultData(20, -1000);
	strSerialNumber = "simulate\\" + strSerialNumber;
	startAlgorithm(strSerialNumber, m_strTrainNumber,resultData);
}

void MainLogicTcp::dataIntegrateAndImageShow(QString strTrainNumber, QVector<float> &resultData)
{

#pragma region 将碳滑板厚度小的数值放在前面，方便后续进行数据处理

	resultData[0] = resultData[0] == -1000 ? 2000 : resultData[0];
	resultData[1] = resultData[1] == -1000 ? 2000 : resultData[1];
	resultData[5] = resultData[5] == -1000 ? 2000 : resultData[5];
	resultData[6] = resultData[6] == -1000 ? 2000 : resultData[6];
	resultData[10] = resultData[10] == -1000 ? 2000 : resultData[10];
	resultData[11] = resultData[11] == -1000 ? 2000 : resultData[11];
	resultData[15] = resultData[15] == -1000 ? 2000 : resultData[15];
	resultData[16] = resultData[16] == -1000 ? 2000 : resultData[16];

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
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[3] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[3]);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[4] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[4]);
	emit mainLogicSendMsg(QStringLiteral("*************MP1_BACK*************"), 0);
	emit mainLogicSendMsg(QStringLiteral("碳滑板最小厚度：") + QString::number(resultData[5], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("中  心  偏  移：") + QString::number(resultData[7], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[8] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[8]);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[9] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[9]);
	emit mainLogicSendMsg(QStringLiteral("*************MP2_FRONT************"), 0);
	emit mainLogicSendMsg(QStringLiteral("碳滑板最小厚度：") + QString::number(resultData[10], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("中  心  偏  移：") + QString::number(resultData[12], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[13] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[13]);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[14] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[14]);
	emit mainLogicSendMsg(QStringLiteral("*************MP2_BACK*************"), 0);
	emit mainLogicSendMsg(QStringLiteral("碳滑板最小厚度：") + QString::number(resultData[15], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("中  心  偏  移：") + QString::number(resultData[17], 'f', 2), 0);
	emit mainLogicSendMsg(QStringLiteral("左 侧 羊角状态：") + (resultData[18] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[18]);
	emit mainLogicSendMsg(QStringLiteral("右 侧 羊角状态：") + (resultData[19] == 1 ? QStringLiteral("正常") : QStringLiteral("异常")), !resultData[19]);
#pragma endregion

#pragma region 显示图像
	iniHelper = ImportDllClass::GetInstance()->m_pIniHelper;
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

#pragma region 数据综合
	mySqlTrainData.train_station = iniHelper->readIniStr("system", "train_station", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
	mySqlTrainData.train_id = m_strTrainNumber;
	mySqlTrainData.train_direction = m_strControlFlag;
	QVector<float> vec1{ resultData[0], resultData[5], resultData[10], resultData[15] };
	float mh_min = 1000;
	for (int i = 0; i < vec1.size(); i++)
	{
		if (mh_min > vec1[i])
		{
			mh_min = vec1[i];
		}
	}
	mySqlTrainData.mh_min = mh_min;

	QVector<float> vec2{ resultData[2], resultData[7], resultData[12], resultData[17] };
	float zxmax_value = -1000;
	for (int i = 0; i < vec2.size(); i++)
	{
		if (zxmax_value < vec2[i])
		{
			zxmax_value = vec2[i];
		}
	}
	mySqlTrainData.zxmax_value = zxmax_value;
	mySqlTrainData.tempmax_value = 1;

	//根据lyj_flag_2等信息对yj_flag进行判断，避免两种逻辑---yxw20230426modify
	/*QVector<float> vec3{ resultData[3], resultData[4], resultData[8], resultData[9],
		resultData[13], resultData[14], resultData[18], resultData[19] };
	int yj_flag = 1;
	for (int i = 0; i < vec3.size(); i++)
	{
		if (0 == vec3[i] || -1000 == vec3[i])
		{
			yj_flag = 0;
		}
	}
	mySqlTrainData.yj_flag = yj_flag;
	int train_status = 0;*/

	//不在此处对trian_status进行判断，统一放在一起---yxw20230426modify
	//if (0 == yj_flag)
	//{
	//	train_status = 1;
	//}
	//mySqlTrainData.train_status = train_status;

	mySqlTrainData.onemh_value_2 = resultData[10];
	mySqlTrainData.twomh_value_2 = resultData[15];
	mySqlTrainData.onemh_value_3 = resultData[0];
	mySqlTrainData.twomh_value_3 = resultData[5];

	if (resultData[12]>resultData[17])
	{
		mySqlTrainData.zx_value_2 = resultData[12];
	}
	else
	{
		mySqlTrainData.zx_value_2 = resultData[17];
	}

	if (resultData[2]>resultData[7])
	{
		mySqlTrainData.zx_value_3 = resultData[2];
	}
	else
	{
		mySqlTrainData.zx_value_3 = resultData[7];
	}

	mySqlTrainData.temp_value_2 = 1;
	mySqlTrainData.temp_value_3 = 1;

	if (resultData[13] == 1 && resultData[18]==1)
	{
		mySqlTrainData.lyj_flag_2 = 1;
	}
	else
	{
		mySqlTrainData.lyj_flag_2 = 0;
	}
	if (resultData[14] == 1 && resultData[19] == 1)
	{
		mySqlTrainData.ryj_flag_2 = 1;
	}
	else
	{
		mySqlTrainData.ryj_flag_2 = 0;
	}
	if (resultData[3] == 1 && resultData[8] == 1)
	{
		mySqlTrainData.lyj_flag_3 = 1;
	}
	else
	{
		mySqlTrainData.lyj_flag_3 = 0;
	}
	if (resultData[4] == 1 && resultData[9] == 1)
	{
		mySqlTrainData.ryj_flag_3 = 1;
	}
	else
	{
		mySqlTrainData.ryj_flag_3 = 0;
	}

	//根据lyj_flag_2等信息对yj_flag进行判断---yxw20230426modify
	int yj_flag = 1;
	if (mySqlTrainData.ryj_flag_2 == 0 || mySqlTrainData.ryj_flag_3 == 0 || mySqlTrainData.lyj_flag_2 == 0 || mySqlTrainData.lyj_flag_3 == 0)
	{
		yj_flag = 0;
	}
	mySqlTrainData.yj_flag = yj_flag;


	QString strRoot = strTrainNumber + "\\RES\\";

	mySqlTrainData.image_addr_3 = "\\" + strRoot + "0\\front_left.jpg;\\" + strRoot + "0\\front_center.jpg;\\"
		+ strRoot + "0\\front_right.jpg;\\" + strRoot + "0\\back_left.jpg;\\" + strRoot + "0\\back_center.jpg;\\"
		+ strRoot + "0\\back_right.jpg";
	mySqlTrainData.image_addr_3.replace("\\", "/");

	mySqlTrainData.image_addr_2 = "\\" + strRoot + "1\\front_left.jpg;\\" + strRoot + "1\\front_center.jpg;\\"
		+ strRoot + "1\\front_right.jpg;\\" + strRoot + "1\\back_left.jpg;\\" + strRoot + "1\\back_center.jpg;\\"
		+ strRoot + "1\\back_right.jpg";
	mySqlTrainData.image_addr_2.replace("\\", "/");

	//统计IMG和RES文件夹下面的图片梳理---yxw20230426modify
	QString strRoot_IMG0 = strRootPath + strTrainNumber + "\\IMG\\0\\";
	QString strRoot_IMG1 = strRootPath + strTrainNumber + "\\IMG\\1\\";
	QString strRoot_RES0 = strRootPath + strTrainNumber + "\\RES\\0\\";
	QString strRoot_RES1 = strRootPath + strTrainNumber + "\\RES\\1\\";

	mySqlTrainData.image_2 = getImageNum(strRoot_IMG0);
	mySqlTrainData.image_3 = getImageNum(strRoot_IMG1);
	mySqlTrainData.image_res_2 = getImageNum(strRoot_RES0);
	mySqlTrainData.image_res_3 = getImageNum(strRoot_RES1);

#pragma endregion

}

int MainLogicTcp::getImageNum(QString imgPath)
{
	QDir *dir = new QDir(imgPath);
	QStringList filter;
	filter << "*.jpg";
	dir->setNameFilters(filter); //过滤文件类型
	QList<QFileInfo> *fileInfo = new QList<QFileInfo>(dir->entryInfoList(filter));
	int count = 0;
	count = fileInfo->count();  //文件个数
	return count;
}

void MainLogicTcp::writeDataToDatabase(QVector<float> resultData)
{
	MySqlHelper *mysqlHelper = ImportDllClass::GetInstance()->m_pMySqlHelper;
	if (mysqlHelper->openSql())
	{

		emit mainLogicSendMsg(QStringLiteral("数据库打开成功！"), 0);
		warnAndAlarmOperate(); //进行报警和预警判断
		QStringList key, value;
		key << "train_id" << "train_station" << "train_direction" << "mh_min" << "zxmax_value"
			<< "tempmax_value" << "yj_flag" << "train_status";
		value << mySqlTrainData.train_id << mySqlTrainData.train_station << mySqlTrainData.train_direction << 
			QString::number(mySqlTrainData.mh_min) << QString::number(mySqlTrainData.zxmax_value)<< 
			QString::number(mySqlTrainData.tempmax_value) << QString::number(mySqlTrainData.yj_flag)<<
			QString::number(mySqlTrainData.train_status);

		if (mysqlHelper->writeSqlData("train_info", key, value))
		{
			emit mainLogicSendMsg(QStringLiteral("train_info数据表写入成功！"), 0);
			mysqlHelper->readSqlValue("train_info", "train_onlyid", m_strTrainOnlyID);
			if ("" == m_strTrainOnlyID)
			{
				emit mainLogicSendMsg(QStringLiteral("train_onlyid读取失败！"), 1);
			}
			else
			{
				key.clear(); value.clear();
				key << "train_onlyid" << "g_num" << "onemh_value" << "twomh_value" << "zx_value" <<
					"temp_value" << "ryj_flag" << "lyj_flag";
				value << m_strTrainOnlyID << QString::number(mySqlTrainData.g_num_2) << QString::number(mySqlTrainData.onemh_value_2) <<
					QString::number(mySqlTrainData.twomh_value_2) << QString::number(mySqlTrainData.zx_value_2) << QString::number(mySqlTrainData.temp_value_2)
					<< QString::number(mySqlTrainData.ryj_flag_2) << QString::number(mySqlTrainData.lyj_flag_2);

				if (mysqlHelper->writeSqlData("g_info", key, value))
				{
					emit mainLogicSendMsg(QStringLiteral("g_info数据表第一次写入成功！"), 0);
				}
				else
				{
					emit mainLogicSendMsg(QStringLiteral("g_info数据表第一次写入失败！"), 1);
				}

				key.clear(); value.clear();
				key << "train_onlyid" << "g_num" << "onemh_value" << "twomh_value" << "zx_value" <<
					"temp_value" << "ryj_flag" << "lyj_flag";
				value << m_strTrainOnlyID << QString::number(mySqlTrainData.g_num_3) << QString::number(mySqlTrainData.onemh_value_3) <<
					QString::number(mySqlTrainData.twomh_value_3) << QString::number(mySqlTrainData.zx_value_3) << QString::number(mySqlTrainData.temp_value_3)
					<< QString::number(mySqlTrainData.ryj_flag_3) << QString::number(mySqlTrainData.lyj_flag_3);
				if (mysqlHelper->writeSqlData("g_info", key, value))
				{
					emit mainLogicSendMsg(QStringLiteral("g_info数据表第二次写入成功！"), 0);
				}
				else
				{
					emit mainLogicSendMsg(QStringLiteral("g_info数据表第二次写入失败！"), 1);
				}

				key.clear(); value.clear();
				key << "train_onlyid" << "g_num" << "image_type" << "image_addr";
				value << m_strTrainOnlyID << QString::number(mySqlTrainData.g_num_2) << QString::number(mySqlTrainData.image_type_2) <<
					mySqlTrainData.image_addr_2;

				if (mysqlHelper->writeSqlData("train_image", key, value))
				{
					emit mainLogicSendMsg(QStringLiteral("train_image数据表第一次写入成功！"), 0);
				}
				else
				{
					emit mainLogicSendMsg(QStringLiteral("train_image数据表第一次写入失败！"), 1);
				}

				key.clear(); value.clear();
				key << "train_onlyid" << "g_num" << "image_type" << "image_addr";
				value << m_strTrainOnlyID << QString::number(mySqlTrainData.g_num_3) << QString::number(mySqlTrainData.image_type_3) <<
					mySqlTrainData.image_addr_3;
				if (mysqlHelper->writeSqlData("train_image", key, value))
				{
					emit mainLogicSendMsg(QStringLiteral("train_image数据表第二次写入成功！"), 0);
				}
				else
				{
					emit mainLogicSendMsg(QStringLiteral("train_image数据表第二次写入失败！"), 1);
				}

				if (0 != mySqlTrainData.fault_rank_2 || 0 != mySqlTrainData.fault_type_2 || 0 != mySqlTrainData.fault_rank_3 || 0 != mySqlTrainData.fault_type_3)
				{
					if (0 != mySqlTrainData.fault_rank_2 || 0 != mySqlTrainData.fault_type_2)
					{
						key.clear(); value.clear();
						key << "train_onlyid" << "fault_type" << "fault_rank" << "one_abrasion_status" << "two_abrasion_status"
							<< "center_line_status" << "temperature_status" << "horn_loss_status" << "device_abnormal_status" << "g_num";
						value << m_strTrainOnlyID << QString::number(mySqlTrainData.fault_type_2) << QString::number(mySqlTrainData.fault_rank_2)
							<< "0" << "0" << "0" << "0" << "0" << "0" << QString::number(mySqlTrainData.g_num_2);
						if (mysqlHelper->writeSqlData("train_fault", key, value))
						{
							emit mainLogicSendMsg(QStringLiteral("train_fault数据表g_num=2写入成功！"), 0);
						}
						else
						{
							emit mainLogicSendMsg(QStringLiteral("train_fault数据表g_num=2写入失败！"), 1);
						}
					}
					if (0 != mySqlTrainData.fault_rank_3 || 0 != mySqlTrainData.fault_type_3)
					{
						key.clear(); value.clear();
						key << "train_onlyid" << "fault_type" << "fault_rank" << "one_abrasion_status" << "two_abrasion_status"
							<< "center_line_status" << "temperature_status" << "horn_loss_status" << "device_abnormal_status" << "g_num";
						value << m_strTrainOnlyID << QString::number(mySqlTrainData.fault_type_3) << QString::number(mySqlTrainData.fault_rank_3)
							<< "0" << "0" << "0" << "0" << "0" << "0" << QString::number(mySqlTrainData.g_num_3);
						if (mysqlHelper->writeSqlData("train_fault", key, value))
						{
							emit mainLogicSendMsg(QStringLiteral("train_fault数据表g_num=3写入成功！"), 0);
						}
						else
						{
							emit mainLogicSendMsg(QStringLiteral("train_fault数据表g_num=3写入失败！"), 1);
						}
					}

				}
				else
				{
					emit mainLogicSendMsg(QStringLiteral("无异常，train_fault数据表无数据写入！"), 0);
				}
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

void MainLogicTcp::postResultDataToWeb(QJsonDocument jdoc, QString strType)
{
	IniHelper *inihelper = ImportDllClass::GetInstance()->m_pIniHelper;
	QString strSystemParamPath = QCoreApplication::applicationDirPath() + "/Params/LogicParam/SystemParam.ini";
	QString strSavePath = iniHelper->readIniStr("system", "image_root_path", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
	QString strJsonUrlPath = inihelper->readIniStr("system", "postUrl", strSystemParamPath);

	//yxw add 默认postUrl
	QString strJsonMeasureUrlPath = inihelper->readIniStr("system", "measurePostUrl", strSystemParamPath);
	QString strJsonAlarmUrlPath = inihelper->readIniStr("system", "alarmPostUrl", strSystemParamPath);
	if (strType == "check_data")
	{
		strJsonUrlPath = strJsonMeasureUrlPath;
	}
	else
	{
		strJsonUrlPath = strJsonAlarmUrlPath;
	}
	m_pNetworkLogic->postHttps(strJsonUrlPath, jdoc.toJson(QJsonDocument::Indented));
	emit mainLogicSendMsg(QStringLiteral("Post地址：") + strJsonUrlPath, 0);
	emit mainLogicSendMsg(QStringLiteral("JSON报文发送完毕"), 0);
	

	QString jsonSavePath = strSavePath + m_strTrainSerialNumber + "/" + strType + "_json_data.json";

	QFile file(jsonSavePath);
	if (file.open(QIODevice::WriteOnly))
	{
		file.write(jdoc.toJson(QJsonDocument::Indented));
		emit mainLogicSendMsg(QStringLiteral("离线JSON数据保存成功"), 0);
		file.close();
	}
	else
	{
		emit mainLogicSendMsg(QStringLiteral("本地离线JSON文件创建失败"), 1);
	}
	emit mainLogicSendMsg(QStringLiteral("JSON数据储存路径：") + jsonSavePath, 0);
}

std::vector<QJsonDocument> MainLogicTcp::generateJsonData(QVector<float> resultData)
{
	QDateTime timeCheckTime = QDateTime::fromString(m_strTrainSerialNumber, "yyyyMMddhhmmss");
	QString strCheckTime = timeCheckTime.toString("yyyy-MM-dd hh:mm:ss");

	//报警Json创建
	QJsonDocument alarmJdoc;
	QJsonArray alarmCheckDataArray;
	QJsonObject alarmMainObj;

	alarmMainObj["record_id"] = m_strTrainSerialNumber;
	alarmMainObj["checkTime"] = strCheckTime;
	alarmMainObj["groupName"] = "GZDT" + m_strLineNumber + "-" + m_strTrainNumber;
	alarmMainObj["jcpCode"] = "GZDT8B-SDG";



	QJsonDocument jdoc;
	QJsonObject mainObj;
	QJsonObject pantographObj;
	QJsonArray measureDataArray;

	mainObj["record_id"] = m_strTrainSerialNumber;
	mainObj["checkTime"] = strCheckTime;
	mainObj["groupName"] = "GZDT" + m_strLineNumber + "-" + m_strTrainNumber;
	mainObj["jcpCode"] = "GZDT8B-SDG";
	mainObj["videoPath"] = "/Resources/" + m_strTrainSerialNumber + "/Video/Video.mp4";

	/*滑板磨耗*/
	// onemh_value_2,twomh_value_2代表是1个弓的两个滑板，同理onemh_value_3，twomh_value_3
	//列车前进方向，2个弓的编号1-2,4个板的编号1、2、2、1, 4个板对应的图像分别为0/front_left.jpg、0/back_right.jpg、1/front_left.jpg、1/back_right.jpg,
	//4个板的磨耗值为onemh_value_3、twomh_value_3、onemh_value_2、twomh_value_2

	/*中心线偏移*/
	//原有逻辑：弓1，/0/front_center.jpg和/0/back_center.jpg取最大值存zx_value_3;
	//这边调整为只传/0/front_center.jpg和/1/front_center.jpg的图像和偏移值，偏移值分别存在resultData[2]和resultData[12]

	/*红外图像*/
	//红外图像：camera1-弓1-temp_value_3，camera2-弓2-temp_value_2

	//请根据上述说明对相关代码进行修改，同时考虑一下主控端变化

	//float fOneMH[2] = { mySqlTrainData.onemh_value_2, mySqlTrainData.onemh_value_3 };
	//float fTwoMH[2] = { mySqlTrainData.twomh_value_2, mySqlTrainData.twomh_value_3 };
	//float allMhValue[2][2] = { fOneMH[2], fTwoMH[2] };
	//float allZxValue[2] = { mySqlTrainData.zx_value_2, mySqlTrainData.zx_value_3};
	//float allHwTemp[2] = { mySqlTrainData.temp_value_2, mySqlTrainData.temp_value_3 };

	float fOneMH[2] = { mySqlTrainData.onemh_value_3, mySqlTrainData.twomh_value_3 };
	float fTwoMH[2] = { mySqlTrainData.onemh_value_2, mySqlTrainData.twomh_value_2 };
	//float allMhValue[2][2] = { fOneMH[2], fTwoMH[2] };
	float allMhValue[2][2] = { mySqlTrainData.onemh_value_3, mySqlTrainData.twomh_value_3, mySqlTrainData.twomh_value_2, mySqlTrainData.onemh_value_2 };
	float allZxValue[2] = { resultData[2], resultData[12] };
	float allHwTemp[2] = { mySqlTrainData.temp_value_3, mySqlTrainData.temp_value_2 };

	int carriagePos[2] = {2, 5};

	for (size_t i = 0; i < 2; i++)
	{
		QJsonObject measureDateObj;

		QString strCarriageNumber = "";
		//根据主控端判断车号
		if (m_strControlFlag == "0")
		{
			if (i == 0)
			{
				strCarriageNumber = m_strLineNumber + "B" + m_strTrainNumber.mid(3, 3);
			}
			else
			{
				strCarriageNumber = m_strLineNumber + "B" + m_strTrainNumber.mid(0, 3);
			}
		}
		else
		{
			if (i == 0)
			{
				strCarriageNumber = m_strLineNumber + "B" + m_strTrainNumber.mid(0, 3);
			}
			else
			{
				strCarriageNumber = m_strLineNumber + "B" + m_strTrainNumber.mid(3, 3);
			}
		}
		measureDateObj["carriageNumber"] = strCarriageNumber;
		measureDateObj["carriagePos"] = QString::number(carriagePos[i]);
		measureDateObj["pos"] = QString::number(i + 1);

		QJsonArray skateboardArray;
		for (size_t j = 0; j < 2; j++)
		{
			QJsonObject skateboardObj;
			skateboardObj["pos"] = QString::number(j + 1);
			QJsonArray checkDataArray;
			QJsonObject checkDataObj;
			checkDataObj["checkItemCode"] = "SDG_HBMH";
			checkDataObj["checkItemName"] = QStringLiteral("滑板磨耗");
			if (i==0)
			{
				if (j == 0)
				{
					checkDataObj["imagePath"] = "/Resources/" + m_strTrainSerialNumber + "/RES/" + QString::number(i) + "/front_left.jpg";
				}
				else
				{
					checkDataObj["imagePath"] = "/Resources/" + m_strTrainSerialNumber + "/RES/" + QString::number(i) + "/back_right.jpg";
				}
			}
			else
			{
				if (j == 0)
				{
					checkDataObj["imagePath"] = "/Resources/" + m_strTrainSerialNumber + "/RES/" + QString::number(i) + "/back_right.jpg";
				}
				else
				{
					checkDataObj["imagePath"] = "/Resources/" + m_strTrainSerialNumber + "/RES/" + QString::number(i) + "/front_left.jpg";
				}
			}
			
			//checkDataObj["pos"] = QString::number(i);
			checkDataObj["pos"] = QString::number(0);
			checkDataObj["value"] = QString::number(allMhValue[i][j]);
			checkDataArray.append(checkDataObj);
			skateboardObj["checkData"] = checkDataArray;
			skateboardArray.append(skateboardObj);

			//磨耗报警
			QJsonObject alarmMhCheckDataObj;
			if (allMhValue[i][j] < m_fMhWarn || allMhValue[i][j] < m_fMhAlarm)
			{
				alarmMhCheckDataObj["alarmPos1"] = QString::number(i + 1);
				alarmMhCheckDataObj["alarmPos2"] = QString::number(j + 1);
				alarmMhCheckDataObj["alarmTime"] = strCheckTime;
				alarmMhCheckDataObj["carriageNumber"] = strCarriageNumber;
				alarmMhCheckDataObj["carriagePos"] = QString::number(carriagePos[i]);
				alarmMhCheckDataObj["checkItemCode"] = "SDG_HBMH";
				alarmMhCheckDataObj["checkItemId"] = "1";
				alarmMhCheckDataObj["modelCode"] = "SDG";
				alarmMhCheckDataObj["modelId"] = "2";
				alarmMhCheckDataObj["alarmValue1"] = QString::number(allMhValue[i][j]);

				if (allMhValue[i][j] < m_fMhAlarm)
				{
					alarmMhCheckDataObj["alarmLevel"] = "3";
				}
				else
				{
					alarmMhCheckDataObj["alarmLevel"] = "2";
				}

				alarmCheckDataArray.append(alarmMhCheckDataObj);
			}
			//////////////////////////////////////////////////////////////////////
		}
		measureDateObj["skateboard"] = skateboardArray;

		QJsonArray zxCheckDataArray;
		QJsonObject zxCheckDataObj;
		zxCheckDataObj["checkItemCode"] = "SDG_ZXXPC";
		zxCheckDataObj["checkItemName"] = QStringLiteral("中心线偏移");
		zxCheckDataObj["imagePath"] = "/Resources/" + m_strTrainSerialNumber + "/RES/" + QString::number(i) + "/front_center.jpg";
		//zxCheckDataObj["pos"] = QString::number(i);
		zxCheckDataObj["pos"] = QString::number(0);
		zxCheckDataObj["value"] = QString::number(allZxValue[i]);
		zxCheckDataArray.append(zxCheckDataObj);

		//中心线
		QJsonObject alarmZxxCheckDataObj;
		if (allZxValue[i] > m_fZXWarn || allZxValue[i] > m_fZXAlarm)
		{
			alarmZxxCheckDataObj["alarmPos1"] = QString::number(i + 1);
			alarmZxxCheckDataObj["alarmPos2"] = QString::number(0);
			alarmZxxCheckDataObj["alarmTime"] = strCheckTime;
			alarmZxxCheckDataObj["carriageNumber"] = strCarriageNumber;
			alarmZxxCheckDataObj["carriagePos"] = QString::number(carriagePos[i]);
			alarmZxxCheckDataObj["checkItemCode"] = "SDG_ZXXPC";
			alarmZxxCheckDataObj["checkItemId"] = "2";
			alarmZxxCheckDataObj["modelCode"] = "SDG";
			alarmZxxCheckDataObj["modelId"] = "2";
			alarmZxxCheckDataObj["alarmValue1"] = QString::number(allZxValue[i]);

			if (allZxValue[i] > m_fZXAlarm)
			{
				alarmZxxCheckDataObj["alarmLevel"] = "3";
			}
			else
			{
				alarmZxxCheckDataObj["alarmLevel"] = "2";
			}
			alarmCheckDataArray.append(alarmZxxCheckDataObj);
		}
		////////////////////////////////////////////////////////////////////////

		QJsonObject hwCheckDataObj;
		hwCheckDataObj["checkItemCode"] = "SDG_HWWD";
		hwCheckDataObj["checkItemName"] = QStringLiteral("红外温度图像");
		hwCheckDataObj["imagePath"] = "/Resources" + m_strIRImagePath[i];
		//hwCheckDataObj["pos"] = QString::number(i);
		hwCheckDataObj["pos"] = QString::number(0);
		hwCheckDataObj["value"] = QString::number(allHwTemp[i]);
		zxCheckDataArray.append(hwCheckDataObj);
		measureDateObj["checkData"] = zxCheckDataArray;
		measureDataArray.append(measureDateObj);

		//红外温度
		QJsonObject alarmHwCheckDataObj;
		if (allHwTemp[i] > m_fHwWarn || allHwTemp[i] > m_fHwAlarm)
		{
			alarmHwCheckDataObj["alarmPos1"] = QString::number(i + 1);
			alarmHwCheckDataObj["alarmPos2"] = QString::number(0);
			alarmHwCheckDataObj["alarmTime"] = strCheckTime;
			alarmHwCheckDataObj["carriageNumber"] = strCarriageNumber;
			alarmHwCheckDataObj["carriagePos"] = QString::number(carriagePos[i]);
			alarmHwCheckDataObj["checkItemCode"] = "SDG_HWWD";
			alarmHwCheckDataObj["checkItemId"] = "3";
			alarmHwCheckDataObj["modelCode"] = "SDG";
			alarmHwCheckDataObj["modelId"] = "2";
			alarmHwCheckDataObj["alarmValue1"] = QString::number(allHwTemp[i]);

			if (allHwTemp[i] > m_fHwAlarm)
			{
				alarmHwCheckDataObj["alarmLevel"] = "3";
			}
			else
			{
				alarmHwCheckDataObj["alarmLevel"] = "2";
			}

			alarmCheckDataArray.append(alarmHwCheckDataObj);
		}
		////////////////////////////////////////////////////////////////////////
	}
	mainObj["measureDatas"] = measureDataArray;
	jdoc.setObject(mainObj);

	alarmMainObj["alarmDatas"] = alarmCheckDataArray;
	alarmJdoc.setObject(alarmMainObj);

	std::vector<QJsonDocument> allJsonData;
	allJsonData.emplace_back(jdoc);
	allJsonData.emplace_back(alarmJdoc);
	return allJsonData;

}

void MainLogicTcp::getIRTemperature()
{

	if (postTimeClock.msecsTo(QDateTime::currentDateTime()) > 60000)
	{
		postJsonData();
	}

	MySqlHelper *mysqlHelper = ImportDllClass::GetInstance()->m_pMySqlHelper;
	if (mysqlHelper->openSql())
	{
		QStringList values;
		if (mysqlHelper->readSqlAllValue("g_info", "temp_value", values, "train_onlyid=" + m_strTrainOnlyID))
		{
			if (values.length() != 2)
			{
				emit mainLogicSendMsg(QStringLiteral("数据库数据存储异常，暂停读取红外温度数据"), 1);
				postJsonData();
			}
			else
			{
				mySqlTrainData.temp_value_3 = values[0].toDouble();
				mySqlTrainData.temp_value_2 = values[1].toDouble();
				if (values[0].toDouble() != 1.0 && values[1].toDouble() != 1.0)
				{
					postJsonData();
				}
			}
		}
		else
		{
			emit mainLogicSendMsg(QStringLiteral("获取红外温度，读取g_info数据失败！"), 1);
		}

		if (!mysqlHelper->closeSql())
		{
			emit mainLogicSendMsg(QStringLiteral("获取红外温度，数据库关闭失败！"), 1);
		}
	}
	else
	{
		emit mainLogicSendMsg(QStringLiteral("获取红外温度，数据库打开失败！"), 1);
	}

}

void MainLogicTcp::postJsonData()
{
	m_pTimerFortemperature->stop();
	QThread::sleep(1);
	MySqlHelper *mysqlHelper = ImportDllClass::GetInstance()->m_pMySqlHelper;

	//yxw add 给一个默认值
	m_strIRImagePath[0] = "/imageloss1.jpg";
	m_strIRImagePath[1] = "/imageloss2.jpg";

	if (mysqlHelper->openSql())
	{
		QStringList values1;
		QString strFilter = "train_onlyid=" + m_strTrainOnlyID + "&&g_num=1";
		if (mysqlHelper->readSqlAllValue("train_image", "image_addr", values1, strFilter))
		{
			if (values1.length() == 1)
			{
				QStringList strList = values1[0].split(";");
				if (strList.length() == 2)
				{
					m_strIRImagePath[0] = strList[0];
					m_strIRImagePath[1] = strList[1];
				}
			}
		}
		else
		{
			emit mainLogicSendMsg(QStringLiteral("获取红外温度，读取train_image数据失败！"), 1);
		}

		if (!mysqlHelper->closeSql())
		{
			emit mainLogicSendMsg(QStringLiteral("获取红外温度，数据库关闭失败！"), 1);
		}
	}
	else
	{
		emit mainLogicSendMsg(QStringLiteral("获取红外温度，数据库打开失败！"), 1);
	}
	std::vector<QJsonDocument> allJsonResult = generateJsonData(finalResultData);
	postResultDataToWeb(allJsonResult[0], "check_data");
	QThread::sleep(1); //暂停1s后推送
	QJsonObject alarmObj = allJsonResult[1].object();
	QJsonArray jArr = alarmObj["alarmDatas"].toArray();
	if (!jArr.isEmpty())
	{
		postResultDataToWeb(allJsonResult[1], "alarm_data");
	}
	//postResultDataToWeb(allJsonResult[1], "alarm_data");
		
}

void MainLogicTcp::warnAndAlarmOperate()
{
	//数据综合之前，重置标志位
	mySqlTrainData.fault_type_2 = 0;
	mySqlTrainData.fault_rank_2 = 0;
	mySqlTrainData.fault_type_3 = 0;
	mySqlTrainData.fault_rank_3 = 0;
	mySqlTrainData.train_status = 0;

	//从数据库读取预警和报警阈值
	MySqlHelper *mysqlHelper = ImportDllClass::GetInstance()->m_pMySqlHelper;
	QString strMhWarn = "", strMhAlarm = "", strZXWarn = "", strZXAlarm = "", strHwWarn = "", strHwAlarm = "";
	bool ret1 = false, ret2 = false, ret3 = false, ret4 = false, ret5 = false, ret6 = false;
	ret1 = mysqlHelper->readSqlValue("train_param", "mh_warn", strMhWarn);
	ret2 = mysqlHelper->readSqlValue("train_param", "mh_alarm", strMhAlarm);
	ret3 = mysqlHelper->readSqlValue("train_param", "zx_warn", strZXWarn);
	ret4 = mysqlHelper->readSqlValue("train_param", "zx_alarm", strZXAlarm);
	ret5 = mysqlHelper->readSqlValue("train_param", "temp_warn", strHwWarn);
	ret6 = mysqlHelper->readSqlValue("train_param", "temp_alarm", strHwAlarm);
	if (!ret1 || !ret2 || !ret3 || !ret4 || !ret5 || !ret6)
	{
		emit mainLogicSendMsg(QStringLiteral("预警和报警值获取异常！"), 1);
		return;
	}

	m_fMhWarn = strMhWarn.toFloat(); m_fMhAlarm = strMhAlarm.toFloat();
	m_fZXWarn = strZXWarn.toFloat(); m_fZXAlarm = strZXAlarm.toFloat();
	m_fHwWarn = strHwWarn.toFloat(); m_fHwAlarm = strHwAlarm.toFloat();

	if (mySqlTrainData.image_2 < 6 || mySqlTrainData.image_3 < 6 || mySqlTrainData.image_res_2 < 6 || mySqlTrainData.image_res_3 < 6)
	{
		mySqlTrainData.fault_type_2 = 0;
		mySqlTrainData.fault_rank_2 = 0;
		mySqlTrainData.fault_type_3 = 0;
		mySqlTrainData.fault_rank_3 = 0;
		mySqlTrainData.train_status = 8;

	}
	else
	{
		if (mySqlTrainData.zx_value_2 > m_fZXAlarm)
		{
			mySqlTrainData.fault_type_2 = 2;
			mySqlTrainData.fault_rank_2 = 2;
			mySqlTrainData.train_status = 5;
		}
		else if (mySqlTrainData.zx_value_2 > m_fZXWarn)
		{
			mySqlTrainData.fault_type_2 = 2;
			mySqlTrainData.fault_rank_2 = 1;
			mySqlTrainData.train_status = 4;
		}

		if (mySqlTrainData.zx_value_3 > m_fZXAlarm)
		{
			mySqlTrainData.fault_type_3 = 2;
			mySqlTrainData.fault_rank_3 = 2;
			mySqlTrainData.train_status = 5;
		}
		else if (mySqlTrainData.zx_value_3 > m_fZXWarn)
		{
			mySqlTrainData.fault_type_3 = 2;
			mySqlTrainData.fault_rank_3 = 1;
			mySqlTrainData.train_status = 4;
		}

		if (mySqlTrainData.lyj_flag_2 == 0 && mySqlTrainData.ryj_flag_2 == 0)
		{
			mySqlTrainData.fault_type_2 = 4;
			mySqlTrainData.fault_rank_2 = 2;
			mySqlTrainData.train_status = 1;
		}
		if (mySqlTrainData.lyj_flag_3 == 0 && mySqlTrainData.ryj_flag_3 == 0)
		{
			mySqlTrainData.fault_type_3 = 4;
			mySqlTrainData.fault_rank_3 = 2;
			mySqlTrainData.train_status = 1;
		}

		if (mySqlTrainData.onemh_value_2 == -1000 || mySqlTrainData.twomh_value_2 == -1000)
		{
			mySqlTrainData.fault_type_2 = 1;
			mySqlTrainData.fault_rank_2 = 3;
			mySqlTrainData.train_status = 8;
		}
		else if (mySqlTrainData.onemh_value_2<m_fMhAlarm || mySqlTrainData.twomh_value_2<m_fMhAlarm)
		{
			mySqlTrainData.fault_type_2 = 1;
			mySqlTrainData.fault_rank_2 = 2;
			mySqlTrainData.train_status = 3;
		}
		else if (mySqlTrainData.onemh_value_2<m_fMhWarn || mySqlTrainData.twomh_value_2<m_fMhWarn)
		{
			mySqlTrainData.fault_type_2 = 1;
			mySqlTrainData.fault_rank_2 = 1;
			mySqlTrainData.train_status = 2;
		}

		if (mySqlTrainData.onemh_value_3 == -1000 || mySqlTrainData.twomh_value_3 == -1000)
		{
			mySqlTrainData.fault_type_3 = 1;
			mySqlTrainData.fault_rank_3 = 3;
			mySqlTrainData.train_status = 8;
		}
		else if (mySqlTrainData.onemh_value_3<m_fMhAlarm || mySqlTrainData.twomh_value_3<m_fMhAlarm)
		{
			mySqlTrainData.fault_type_3 = 1;
			mySqlTrainData.fault_rank_3 = 2;
			mySqlTrainData.train_status = 3;
		}
		else if (mySqlTrainData.onemh_value_3<m_fMhWarn || mySqlTrainData.twomh_value_3<m_fMhWarn)
		{
			mySqlTrainData.fault_type_3 = 1;
			mySqlTrainData.fault_rank_3 = 1;
			mySqlTrainData.train_status = 2;
		}

		if (mySqlTrainData.onemh_value_2<20.0 || mySqlTrainData.twomh_value_2<20.0 ||
			mySqlTrainData.onemh_value_3<20.0 || mySqlTrainData.twomh_value_3<20.0)
		{
			mySqlTrainData.fault_type_3 = 1;
			mySqlTrainData.fault_rank_3 = 3;
			mySqlTrainData.train_status = 8;
		}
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