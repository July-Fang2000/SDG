#pragma once

#include "dealfile_global.h"
#include <QSqlDatabase>
#include <QtSql>
#include <QSqlDriver>
#include <QObject>

class DEALFILE_EXPORT MySqlHelper:QObject
{
	Q_OBJECT
public:
	MySqlHelper();
	~MySqlHelper();

	virtual bool openSql();
	virtual bool writeSqlData(QString sheetName, QStringList key, QStringList value);
	virtual void closeSql();


private:
	QSqlTableModel *m_pModel = NULL;
	QSqlDatabase m_Database;


public:
	static MySqlHelper *_instance;
};

extern "C"
{

	DEALFILE_EXPORT MySqlHelper *MySqlInstance();
}
