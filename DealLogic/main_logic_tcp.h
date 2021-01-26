#pragma once

#include "deallogic_global.h"
#include "tcp_logic.h"
#include "..\DealPantographAlgorithm\AlgorithmOperateModul.h"


#include <QObject>
#include <QTimer>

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
	void startAlgorithm(QString strTrainNumber, QVector<float> &resultData);
	void dataIntegrateAndImageShow(QString strTrainNumber,QVector<float> &resultData);
	void writeDataToDatabase(QVector<float> resultData);
	void warnAndAlarmOperate();

private:
	AlgorithmOperateModul *m_pAlgorithm = NULL;
	QString m_strTrainSerialNumber = "12341234123456";
	QString m_strTrainNumber = "098099";
	QString m_strControlFlag = "0";

private:
	struct MySqlTrainData
	{
		QString train_id = "098099";
		QString train_station = QStringLiteral("ÄÏÕ¾");
		QString train_direction = "0";
		float mh_min = -1000;
		float zxmax_value = -1000;
		float tempmax_value = -1000;
		int yj_flag = -1000;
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