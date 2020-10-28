#ifndef IMPORTDLLCLASS_H
#define IMPORTDLLCLASS_H

#include "..\DealFile\ini_helper.h"
#include "..\DealFile\log_helper.h"


#include "..\DealLogic\main_logic_tcp.h"

#include "..\DealPantographAlgorithm\AlgorithmOperateModul.h"

#include <QObject>
#include <QLibrary>


class  ImportDllClass
{
public:
	 ImportDllClass();
	 ~ImportDllClass();


public:

	IniHelper *m_pIniHelper = NULL;
	LogHelper *m_pLogHelper = NULL;

	MainLogicTcp *m_pMainLogic = NULL;

	AlgorithmOperateModul *m_pAlgorithmOperateModul = NULL;


	static ImportDllClass *_instance;
	static ImportDllClass *GetInstance();

};


#endif // !IMPORTDLLCLASS_H
