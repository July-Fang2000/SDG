#include "AlgorithmOperateModul.h"


AlgorithmOperateModul::AlgorithmOperateModul(QObject *parent): QObject(parent)
{
}

AlgorithmOperateModul::~AlgorithmOperateModul()
{
}


void AlgorithmOperateModul::runAlgorithmCallBack(QString imageFLPath, QString imageFRPath, QString imageFCPath,
	QString imageBLPath, QString imageBRPath, QString imageBCPath, QVector<float> &resultDate)
{
	try
	{
		run_FL_AlgorithmCallBack(imageFLPath, resultDate);
	}
	catch (...){}

	try
	{
		run_FR_AlgorithmCallBack(imageFRPath, resultDate);
	}
	catch (...) {}

	try
	{
		run_FC_AlgorithmCallBack(imageFCPath, resultDate);
	}
	catch (...) {}

	try
	{
		run_BL_AlgorithmCallBack(imageBLPath, resultDate);
	}
	catch (...) {}

	try
	{
		run_BR_AlgorithmCallBack(imageBRPath, resultDate);
	}
	catch (...) {}

	try
	{
		run_BC_AlgorithmCallBack(imageBCPath, resultDate);
	}
	catch (...) {}

}


void AlgorithmOperateModul::run_FL_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate)
{
	//具体算法实施

}

void AlgorithmOperateModul::run_FR_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate)
{
	//具体算法实施

}

void AlgorithmOperateModul::run_FC_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate)
{
	//具体算法实施

}

void AlgorithmOperateModul::run_BL_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate)
{
	//具体算法实施

}

void AlgorithmOperateModul::run_BR_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate)
{
	//具体算法实施

}

void AlgorithmOperateModul::run_BC_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate)
{
	//具体算法实施

}


AlgorithmOperateModul* AlgorithmOperateModul::_instance = NULL;
DEALPANTOGRAPHALGORITHM_EXPORT AlgorithmOperateModul* getAlgorithmInstance()
{
	if (NULL == AlgorithmOperateModul::_instance)
	{
		AlgorithmOperateModul::_instance = new AlgorithmOperateModul();
	}
	return AlgorithmOperateModul::_instance;
}