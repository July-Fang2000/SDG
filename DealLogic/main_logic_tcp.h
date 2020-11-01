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

private:
	AlgorithmOperateModul *m_pAlgorithm = NULL;
	QString m_strTrainSerialNumber = "12341234123456";
	QString m_strTrainNumber = "098099";
	QString m_strControlFlag = "0";

public:
	static MainLogicTcp *_instance;
	TcpClient *m_pTcpClient;
	QTimer *m_pTimer;

};

extern "C"
{
	DEALLOGIC_EXPORT MainLogicTcp *getMainLogicInstance();
}