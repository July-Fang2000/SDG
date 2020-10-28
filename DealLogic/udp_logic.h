#pragma once

#include "..\DealCommon\path_define_file.h"

#include <QObject>
#include <QUdpSocket>
#include <QBitArray>
#include <QMap>


class UDPLogic : public QObject
{
	Q_OBJECT

public:
	UDPLogic();
	~UDPLogic();


public:
	void initialConnect(QString severIp, int severPort, QString clientIp, int clientPort);
	void sendData(QByteArray  msg);

	QString getRecvData() { return m_strData; }
	bool getDataFlag() { return m_bDataFlag; }
	void setDataFlag(bool flag) { m_bDataFlag = flag; }

	private slots:
	void readDataProgram();


public:
	QMap<int, QString> m_MapServeInfo;

private:

	QString m_strSeverIP;
	int m_nServerPort;
	QString m_strClientIP;
	int m_nClientPort;
	QString m_strData;
	bool m_bDataFlag;
	QUdpSocket *m_pUDPSocket;

};
