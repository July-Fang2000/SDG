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

private:
	void runImageLogic(QString strTrainNumber, int controlStationFlag);
	void startAlgorithm(QString strTrainNumber, QVector<float> &resultData);

private:
	AlgorithmOperateModul *m_pAlgorithm = NULL;

public:
	static MainLogicTcp *_instance;
	TcpClient *m_pTcpClient;
	QTimer *m_pTimer;

};

extern "C"
{
	DEALLOGIC_EXPORT MainLogicTcp *getMainLogicInstance();
}