#pragma once

#include "deallogic_global.h"
#include "tcp_logic.h"
#include "..\DealPantographAlgorithm\AlgorithmOperateModul.h"
#include "..\DealFile\ini_helper.h"

#include <QObject>
#include <QTimer>
#include "network_logic.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>
#include <qtimer.h>


class DEALLOGIC_EXPORT MainLogicTcp : public QObject
{
	Q_OBJECT

public:
	MainLogicTcp(QObject *parent = Q_NULLPTR);
	~MainLogicTcp();

	virtual void initialConnection();
	virtual void simulateTrigger(QString trainNumber);

	private slots:
	void mainLogicRun(QByteArray bytes);

signals:
	void mainLogicSendMsg(QString msg, int msgFlag);
	void mainLogicSendTrainNum(QString strTrainNum);
	void mainLogicShowImage(QString image1, QString image2, QString image3, int flag);

private:
	void runImageLogic();
	void startAlgorithm(QString strSerialNumber,QString strTrainNum, QVector<float> &resultData);
	void dataIntegrateAndImageShow(QString strTrainNumber,QVector<float> &resultData);
	void writeDataToDatabase(QVector<float> resultData);
	void warnAndAlarmOperate();
	int getImageNum(QString imgPath);
	void postResultDataToWeb(QJsonDocument jdc, QString strType);
	std::vector<QJsonDocument> generateJsonData(QVector<float> resultData);
	void postJsonData();
	void getIRTemperature();

private:
	AlgorithmOperateModul *m_pAlgorithm = NULL;
	QString m_strTrainSerialNumber = "12341234123456";
	QString m_strTrainNumber = "098099";
	QString m_strControlFlag = "0";
	QString m_strLineNumber = "08";
	QString m_strTrainOnlyID = "";
	QTimer* m_pTimerFortemperature = nullptr;
	QVector<float> finalResultData;
	QDateTime postTimeClock;
	QString m_strIRImagePath[2];

	IniHelper *iniHelper = NULL;
	NetworkLogic *m_pNetworkLogic = NULL;

	//为推送报警数据创建报警变量数值
	float m_fMhWarn = 0.0;
	float m_fMhAlarm = 0.0;
	float m_fZXWarn = 0.0;
	float m_fZXAlarm = 0.0;
	float m_fHwWarn = 0.0;
	float m_fHwAlarm = 0.0;


private:
	struct MySqlTrainData
	{
		QString train_id = "098099";
		QString train_station = QStringLiteral("滘心");
		QString train_direction = "0";
		float mh_min = -1000;
		float zxmax_value = -1000;
		float tempmax_value = -1000;
		int yj_flag = 1;//默认为1正常，而不是-1000---yxw20230426jodify
		int train_status = 0;

		int g_num_2 = 2;
		float onemh_value_2 = -1000;
		float twomh_value_2 = -1000;
		float zx_value_2 = -1000;
		float temp_value_2 = -1000;
		int ryj_flag_2 = -1000;
		int lyj_flag_2 = -1000;

		int image_type_2 = 0;
		QString image_addr_2 = "123456";

		int fault_type_2 = 0;
		int fault_rank_2 = 0;

		int g_num_3 = 3;
		float onemh_value_3 = -1000;
		float twomh_value_3 = -1000;
		float zx_value_3 = -1000;
		float temp_value_3 = -1000;
		int ryj_flag_3 = -1000;
		int lyj_flag_3 = -1000;

		int image_type_3 = 0;
		QString image_addr_3 = "123456";

		int fault_type_3 = 0;
		int fault_rank_3 = 0;

		//新增图片统计变量---yxw20230426jodify
		int image_2 = 0;
		int image_3 = 0;
		int image_res_2 = 0;
		int image_res_3 = 0;

	};
	MySqlTrainData mySqlTrainData;

public:
	static MainLogicTcp *_instance;
	TcpServer *m_pTcpServer;
	QTimer *m_pTimer ;

};

extern "C"
{
	DEALLOGIC_EXPORT MainLogicTcp *getMainLogicInstance();
}