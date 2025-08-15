#pragma once

#include"dealpantographalgorithm_global.h"
#include <QObject>
#include <QVector>
#include <HalconCpp.h>
#include <HDevEngineCpp.h>
#include "..\DealFile\log_helper.h"

using namespace HalconCpp;
using namespace HDevEngineCpp;

class DEALPANTOGRAPHALGORITHM_EXPORT AlgorithmOperateModul : public QObject
{
	Q_OBJECT

public:
	AlgorithmOperateModul(QObject *parent=Q_NULLPTR);
	~AlgorithmOperateModul();

public:
	//算法进入的唯一接口，传入为图像路径，传出为检测结果
	virtual void runAlgorithmCallBack(QString imageFL0Path,QString imageFR0Path,QString imageFC0Path,
		QString imageBL0Path, QString imageBR0Path, QString imageBC0Path, QString imageFL1Path, 
		QString imageFR1Path, QString imageFC1Path,QString imageBL1Path, QString imageBR1Path, 
		QString imageBC1Path, QString m_strTrainNumber,QVector<float> &resultDate);

private:
	void run_FL_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber,QVector<float> &resultDate);
	void run_FR_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_FC_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_BL_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_BR_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_BC_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_FL_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_FR_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_FC_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_BL_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_BR_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);
	void run_BC_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate);

private:
	HDevProgram *m_pHProgram = NULL;
	HDevProcedure *m_pProcedure = NULL;
	LogHelper *m_pLogHelper = NULL;

public:
	static AlgorithmOperateModul *_instance;

};

extern "C"
{
	DEALPANTOGRAPHALGORITHM_EXPORT AlgorithmOperateModul* getAlgorithmInstance();
}