#include "network_logic.h"

NetworkLogic::NetworkLogic(QObject *parent) : QObject(parent)
{
	naManager = new QNetworkAccessManager(this);
	QMetaObject::Connection connRet = QObject::connect(naManager, SIGNAL(finished(QNetworkReply*)), this, SLOT(requestFinished(QNetworkReply*)));
	Q_ASSERT(connRet);
}

NetworkLogic::~NetworkLogic()
{
	if (NULL != naManager)
	{
		delete naManager;
	}
	naManager = NULL;
}


void NetworkLogic::getHttps(QString strUrlPath)
{
	try
	{
		request.setUrl(QUrl(strUrlPath));
		QNetworkReply* reply = naManager->get(request);
	}
	catch (...)
	{
		sendHttpsMsg(QStringLiteral("Get网络数据出错！"), 1);
	}
}

void NetworkLogic::postHttps(QString strUrlPath, QByteArray postData)
{
	try
	{
		request.setHeader(QNetworkRequest::ContentTypeHeader, QVariant("application/json"));
		request.setRawHeader("X-Token", "@HGD8k2XZRAatwAGnphMhH&Fd&vDyEm3mwKNW4EGzz8R!Q&");
		request.setUrl(QUrl(strUrlPath));
		QNetworkReply* reply = naManager->post(request, postData);
	}
	catch (...)
	{
		sendHttpsMsg(QStringLiteral("Post网络数据出错！"), 1);
	}
}

void NetworkLogic::requestFinished(QNetworkReply* reply)
{
	QString strHttpReturn = "[";
	// 获取http状态码
	QVariant statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
	if (statusCode.isValid())
	{
		strHttpReturn += "Status: " + statusCode.toString() + ";";
	}
	QVariant reason = reply->attribute(QNetworkRequest::HttpReasonPhraseAttribute).toString();
	if (reason.isValid())
	{
		strHttpReturn += "Reason: " + reason.toString() + ";";
	}
	QNetworkReply::NetworkError err = reply->error();
	if (err != QNetworkReply::NoError) 
	{
		sendHttpsMsg("Failed: " + reply->errorString(), 1);
	}
	else 
	{
		// 获取返回内容
		strHttpReturn += reply->readAll() + "]";
		sendHttpsMsg(strHttpReturn, 0);
	}

}