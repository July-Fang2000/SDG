
#include "mysql_helper.h"
#include "..\DealFile\ini_helper.h"
#include "..\DealCommon\path_define_file.h"

MySqlHelper::MySqlHelper()
{
	m_pModel = new QSqlTableModel();
}

MySqlHelper::~MySqlHelper()
{
	if (NULL != m_pModel)
	{
		delete m_pModel;
	}
	m_pModel = NULL;



}

bool MySqlHelper::openSql()
{
	try
	{
		IniHelper *inihelper = IniInstance();
		QString mySqlHostName = inihelper->readIniStr("system", "sql_host_name", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		QString mySqlDatabaseName = inihelper->readIniStr("system", "sql_database_name", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		QString mySqlAccount = inihelper->readIniStr("system", "sql_account", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		QString mySqlPassword = inihelper->readIniStr("system", "sql_password", m_strAllSoftGrabParamPath + "LogicParam\\SystemParam.ini");
		m_Database = QSqlDatabase::addDatabase("QMYSQL");
		m_Database.setHostName(mySqlHostName);
		m_Database.setDatabaseName(mySqlDatabaseName);
		m_Database.setUserName(mySqlAccount);
		m_Database.setPassword(mySqlPassword);
		if (m_Database.open())
		{
			return true;
		}
		else
		{
			qDebug() << m_Database.lastError().text() << endl;
			return false;
		}
	}
	catch (...)
	{
		return false;
	}
}

bool MySqlHelper::writeSqlData(QString sheetName, QStringList key, QStringList value)
{
	try
	{
		m_pModel->setTable(sheetName);
		QSqlRecord m_record = m_pModel->record();
		for (int i = 0; i < key.length(); i++)
		{
			m_record.setValue(key[i], value[i]);
		}
		m_pModel->insertRecord(-1, m_record);
		m_pModel->submitAll();
		return true;
	}
	catch (...)
	{
		return false;
	}
}
void MySqlHelper::closeSql()
{
	m_Database.close();
}


MySqlHelper *MySqlHelper::_instance = NULL;
DEALFILE_EXPORT MySqlHelper *MySqlInstance()
{
	if (MySqlHelper::_instance == NULL)
	{
		MySqlHelper::_instance = new MySqlHelper();
	}
	return MySqlHelper::_instance;
}