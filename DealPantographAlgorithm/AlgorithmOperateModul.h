#pragma once

#include"dealpantographalgorithm_global.h"
#include <QObject>
#include <QVector>

class DEALPANTOGRAPHALGORITHM_EXPORT AlgorithmOperateModul : public QObject
{
	Q_OBJECT

public:
	AlgorithmOperateModul(QObject *parent=Q_NULLPTR);
	~AlgorithmOperateModul();

public:
	//算法进入的唯一接口，传入为图像路径，传出为检测结果
	virtual void runAlgorithmCallBack(QString imageFLPath,QString imageFRPath,QString imageFCPath,
		QString imageBLPath, QString imageBRPath, QString imageBCPath, QVector<float> &resultDate);

private:
	void run_FL_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate);
	void run_FR_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate);
	void run_FC_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate);
	void run_BL_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate);
	void run_BR_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate);
	void run_BC_AlgorithmCallBack(QString imagePath, QVector<float> &resultDate);

public:
	static AlgorithmOperateModul *_instance;

};

extern "C"
{
	DEALPANTOGRAPHALGORITHM_EXPORT AlgorithmOperateModul* getAlgorithmInstance();
}