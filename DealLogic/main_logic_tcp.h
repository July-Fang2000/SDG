#pragma once

#include "deallogic_global.h"
#include "tcp_logic.h"


#include <QObject>
#include <QTimer>

class DEALLOGIC_EXPORT MainLogicTcp : public QObject
{
	Q_OBJECT

public:
	MainLogicTcp(QObject *parent = Q_NULLPTR);
	~MainLogicTcp();

	virtual void initialConnection();

	private slots:
	void mainLogicRun(QByteArray bytes);


signals:
	void mainLogicSendMsg(QString msg, int msgFlag);


public:
	static MainLogicTcp *_instance;
	TcpClient *m_pTcpClient;
	QTimer *m_pTimer;

};

extern "C"
{
	DEALLOGIC_EXPORT MainLogicTcp *getMainLogicInstance();
}