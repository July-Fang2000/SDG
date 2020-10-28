#include "udp_logic.h"
#include "..\DealFile\ini_helper.h"
#include <QtConcurrent\QtConcurrent>
#include <QDebug>

UDPLogic::UDPLogic(): QObject()
{
	SetGlobalParamPath(QCoreApplication::applicationDirPath());
	m_pUDPSocket = new QUdpSocket();
	connect(m_pUDPSocket, SIGNAL(readyRead()), this, SLOT(readDataProgram()));
	m_bDataFlag = false;


}

UDPLogic::~UDPLogic()
{
	if (NULL != m_pUDPSocket)
	{
		m_pUDPSocket->close();
		m_pUDPSocket->deleteLater();
	}
}

void UDPLogic::initialConnect(QString severIp, int severPort, QString clientIp, int clientPort)
{
	m_strSeverIP = severIp;
	m_nServerPort = severPort;
	m_strClientIP = clientIp;
	m_nClientPort = clientPort;
	m_pUDPSocket->bind(m_nClientPort, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
	QtConcurrent::run(this, &UDPLogic::readDataProgram);

}

void UDPLogic::sendData(QByteArray  msg)
{
	QMap<int, QString>::iterator it = m_MapServeInfo.begin();
	
	for (; it != m_MapServeInfo.end(); it++)
	{
		m_pUDPSocket->writeDatagram(msg, QHostAddress(it.value()), it.key());
	}
}


void UDPLogic::readDataProgram()
{
	QByteArray recvData;
	while (m_pUDPSocket->hasPendingDatagrams())
	{
		recvData.resize(m_pUDPSocket->pendingDatagramSize());
		m_pUDPSocket->readDatagram(recvData.data(), recvData.size());
		m_strData = QString(recvData);
		m_bDataFlag = true;
	}
}


