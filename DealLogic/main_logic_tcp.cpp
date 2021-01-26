#include "main_logic_tcp.h"
#include "..\DealFile\ini_helper.h"
#include "import_dll_class.h"
#include "..\DealCommon\path_define_file.h"
#include "..\DealFile\mysql_helper.h"

#include <QThread>
#include <QtConcurrent\QtConcurrent>


MainLogicTcp::MainLogicTcp(QObject *parent): QObject(parent)
{
	m_pTcpServer = NULL;
	m_pAlgorithm = ImportDllClass::GetInstance()->m_pAlgorithmOperateModul;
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
		IniHelper *inihelper = ImportDllClass::GetInstance()->m_pIniHelper;
		QString m_strLocalIP = inihelper->readIniStr("system", "local_ip", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		emit mainLogicSendMsg(QStringLiteral("本地IP：") + m_strLocalIP, 0);
		int m_nLocalPort = inihelper->readIniInt("system", "local_port", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		emit mainLogicSendMsg(QStringLiteral("本地端口号：") + QString::number(m_nLocalPort), 0);

		m_pTcpServer = new TcpServer();
		m_pTcpServer->initialParam(m_nLocalPort);

		emit mainLogicSendMsg(QStringLiteral("通讯模块设置成功"), 0);
		connect(m_pTcpServer, SIGNAL(pushSocketData(QByteArray)), this, SLOT(mainLogicRun(QByteArray)));
		connect(m_pTcpServer, SIGNAL(sendStateMsg(QString, int)), this, SIGNAL(mainLogicSendMsg(QString, int)));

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

	QVector<float> vec3{ resultData[3], resultData[4], resultData[8], resultData[9],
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
	int train_status = 0;
	if (0 == yj_flag)
	{
		train_status = 1;
	}
	mySqlTrainData.train_status = train_status;

	mySqlTrainData.onemh_value_2 = resultData[10];
	mySqlTrainData.twomh_value_2 = resultData[15];
	mySqlTrainData.onemh_value_3 = resultData[0];
	mySqlTrainData.twomh_value_3 = resultData[5];

	if (resultData[2]>resultData[7])
	{
		mySqlTrainData.zx_value_2 = resultData[12];
	}
	else
	{
		mySqlTrainData.zx_value_2 = resultData[17];
	}

	if (resultData[12]>resultData[17])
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

	QString strRoot = strTrainNumber + "\\RES\\";

	mySqlTrainData.image_addr_3 = "\\" + strRoot + "0\\front_left.jpg;\\" + strRoot + "0\\front_center.jpg;\\"
		+ strRoot + "0\\front_right.jpg;\\" + strRoot + "0\\back_left.jpg;\\" + strRoot + "0\\back_center.jpg;\\"
		+ strRoot + "0\\back_right.jpg";
	mySqlTrainData.image_addr_3.replace("\\", "/");

	mySqlTrainData.image_addr_2 = "\\" + strRoot + "1\\front_left.jpg;\\" + strRoot + "1\\front_center.jpg;\\"
		+ strRoot + "1\\front_right.jpg;\\" + strRoot + "1\\back_left.jpg;\\" + strRoot + "1\\back_center.jpg;\\"
		+ strRoot + "1\\back_right.jpg";
	mySqlTrainData.image_addr_2.replace("\\", "/");

#pragma endregion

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
			QString m_strTrainOnlyID = "";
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
	QString strMhWarn = "", strMhAlarm = "", strZXWarn = "", strZXAlarm = "";
	bool ret1 = false, ret2 = false, ret3 = false, ret4 = false;
	ret1 = mysqlHelper->readSqlValue("train_param", "mh_warn", strMhWarn);
	ret2 = mysqlHelper->readSqlValue("train_param", "mh_alarm", strMhAlarm);
	ret3 = mysqlHelper->readSqlValue("train_param", "zx_warn", strZXWarn);
	ret4 = mysqlHelper->readSqlValue("train_param", "zx_alarm", strZXAlarm);
	if (!ret1 || !ret2 || !ret3 || !ret4)
	{
		emit mainLogicSendMsg(QStringLiteral("预警和报警值获取异常！"), 1);
		return;
	}

	float nMhWarn = strMhWarn.toFloat(); float nMhAlarm = strMhAlarm.toFloat();
	float nZXWarn = strZXWarn.toFloat(); float nZXAlarm = strZXAlarm.toFloat();

	if (mySqlTrainData.zx_value_2 > nZXAlarm)
	{
		mySqlTrainData.fault_type_2 = 2;
		mySqlTrainData.fault_rank_2 = 2;
		mySqlTrainData.train_status = 5;
	}
	else if (mySqlTrainData.zx_value_2 > nZXWarn)
	{
		mySqlTrainData.fault_type_2 = 2;
		mySqlTrainData.fault_rank_2 = 1;
		mySqlTrainData.train_status = 4;
	}

	if (mySqlTrainData.zx_value_3 > nZXAlarm)
	{
		mySqlTrainData.fault_type_3 = 2;
		mySqlTrainData.fault_rank_3 = 2;
		mySqlTrainData.train_status = 5;
	}
	else if (mySqlTrainData.zx_value_3 > nZXWarn)
	{
		mySqlTrainData.fault_type_3 = 2;
		mySqlTrainData.fault_rank_3 = 1;
		mySqlTrainData.train_status = 4;
	}

	if (mySqlTrainData.lyj_flag_2 == 0 || mySqlTrainData.ryj_flag_2 == 0)
	{
		mySqlTrainData.fault_type_2 = 4;
		mySqlTrainData.fault_rank_2 = 2;
		mySqlTrainData.train_status = 1;
	}
	if (mySqlTrainData.lyj_flag_3 == 0 || mySqlTrainData.ryj_flag_3 == 0)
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
	else if (mySqlTrainData.onemh_value_2<nMhAlarm || mySqlTrainData.twomh_value_2<nMhAlarm)
	{
		mySqlTrainData.fault_type_2 = 1;
		mySqlTrainData.fault_rank_2 = 2;
		mySqlTrainData.train_status = 3;
	}
	else if (mySqlTrainData.onemh_value_2<nMhWarn || mySqlTrainData.twomh_value_2<nMhWarn)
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
	else if (mySqlTrainData.onemh_value_3<nMhAlarm || mySqlTrainData.twomh_value_3<nMhAlarm)
	{
		mySqlTrainData.fault_type_3 = 1;
		mySqlTrainData.fault_rank_3 = 2;
		mySqlTrainData.train_status = 3;
	}
	else if (mySqlTrainData.onemh_value_3<nMhWarn || mySqlTrainData.twomh_value_3<nMhWarn)
	{
		mySqlTrainData.fault_type_3 = 1;
		mySqlTrainData.fault_rank_3 = 1;
		mySqlTrainData.train_status = 2;
	}

	if (mySqlTrainData.onemh_value_2<20.0 || mySqlTrainData.twomh_value_2<20.0||
		mySqlTrainData.onemh_value_3<20.0 || mySqlTrainData.twomh_value_3<20.0)
	{
		mySqlTrainData.fault_type_3 = 1;
		mySqlTrainData.fault_rank_3 = 3;
		mySqlTrainData.train_status = 8;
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