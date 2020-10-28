
#include "import_dll_class.h"

ImportDllClass::ImportDllClass()
{
	typedef IniHelper* (*IniHelperFun)();
	typedef LogHelper* (*LogHelperFun)();
	QLibrary *DealFileDll = new QLibrary("DealFile.dll");
	if (DealFileDll->load())
	{
		IniHelperFun iniHelperFun = (IniHelperFun)DealFileDll->resolve("IniInstance");
		if (iniHelperFun)
		{
			m_pIniHelper = iniHelperFun();
		}
		LogHelperFun logHelperFun = (LogHelperFun)DealFileDll->resolve("LogInstance");
		if (logHelperFun)
		{
			m_pLogHelper = logHelperFun();
		}
	}

	typedef MainLogicTcp* (*MainLogicFun)();
	QLibrary *DealLogicDll = new QLibrary("DealLogic.dll");
	if (DealLogicDll->load())
	{
		MainLogicFun mainLogicFun = (MainLogicFun)DealLogicDll->resolve("getMainLogicInstance");
		if (mainLogicFun)
		{
			m_pMainLogic = mainLogicFun();
		}
	}

	typedef AlgorithmOperateModul* (*AlgorithmOperateModulFun)();
	QLibrary *DealPantographAlgDll = new QLibrary("DealPantographAlgorithm");
	if (DealPantographAlgDll->load())
	{
		AlgorithmOperateModulFun algorithmOperateModulFun = (AlgorithmOperateModulFun)DealPantographAlgDll->resolve("getAlgorithmInstance");
		if (algorithmOperateModulFun)
		{
			m_pAlgorithmOperateModul = algorithmOperateModulFun();
		}
	}

}
ImportDllClass::~ImportDllClass()
{

}

ImportDllClass* ImportDllClass::_instance = NULL;
ImportDllClass* ImportDllClass::GetInstance()
{
	if (NULL == ImportDllClass::_instance)
	{
		ImportDllClass::_instance = new ImportDllClass();
	}
	return ImportDllClass::_instance;
}