#include "AlgorithmOperateModul.h"
#include "..\DealCommon\path_define_file.h"
#include "import_dll_class.h"
#include <QDir> 
#include <QFileInfo>

AlgorithmOperateModul::AlgorithmOperateModul(QObject *parent): QObject(parent)
{
	HDevEngineCpp::HDevEngine().SetEngineAttribute("debug_port", 57785);
	HDevEngineCpp::HDevEngine().SetEngineAttribute("debug_password", "12345678");
	HDevEngineCpp::HDevEngine().StartDebugServer();

	m_pProcedure = new HDevProcedure();
	m_pHProgram = new HDevProgram();
	m_pLogHelper = ImportDllClass::GetInstance()->m_pLogHelper;
}

AlgorithmOperateModul::~AlgorithmOperateModul()
{
	if (NULL != m_pProcedure)
	{
		delete m_pProcedure;
	}
	m_pProcedure = NULL;

	if (NULL != m_pHProgram)
	{
		delete m_pHProgram;
	}
	m_pHProgram = NULL;
	HDevEngineCpp::HDevEngine().StopDebugServer();
}


void AlgorithmOperateModul::runAlgorithmCallBack(QString imageFL0Path, QString imageFR0Path, QString imageFC0Path,
	QString imageBL0Path, QString imageBR0Path, QString imageBC0Path, QString imageFL1Path,QString imageFR1Path, 
	QString imageFC1Path, QString imageBL1Path, QString imageBR1Path,QString imageBC1Path, QString m_strTrainNumber,QVector<float> &resultDate)
{
	try
	{
		run_FL_0_AlgorithmCallBack(imageFL0Path, m_strTrainNumber,resultDate);
	}
	catch (...){ m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法FL_0执行出错")); }

	try
	{
		run_FR_0_AlgorithmCallBack(imageFR0Path, m_strTrainNumber, resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法FR_0执行出错")); }

	try
	{
		run_FC_0_AlgorithmCallBack(imageFC0Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法FC_0执行出错")); }

	try
	{
		run_BL_0_AlgorithmCallBack(imageBL0Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法BL_0执行出错")); }

	try
	{
		run_BR_0_AlgorithmCallBack(imageBR0Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法BR_0执行出错")); }

	try
	{
		run_BC_0_AlgorithmCallBack(imageBC0Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法BC_0执行出错")); }

	try
	{
		run_FL_1_AlgorithmCallBack(imageFL1Path, m_strTrainNumber,resultDate);
	}
	catch (...){ m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法FL_1执行出错")); }

	try
	{
		run_FR_1_AlgorithmCallBack(imageFR1Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法FR_1执行出错")); }

	try
	{
		run_FC_1_AlgorithmCallBack(imageFC1Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法FC_1执行出错")); }

	try
	{
		run_BL_1_AlgorithmCallBack(imageBL1Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法BL_1执行出错")); }

	try
	{
		run_BR_1_AlgorithmCallBack(imageBR1Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法BR_1执行出错")); }

	try
	{
		run_BC_1_AlgorithmCallBack(imageBC1Path, m_strTrainNumber,resultDate);
	}
	catch (...) { m_pLogHelper->writeError("AlgorithmErr", QStringLiteral("算法BC_1执行出错")); }

}


void AlgorithmOperateModul::run_FL_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "front_left_0.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[0] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length()-1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple out_number;
	CountObj(out_image, &out_number);
	if (out_number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}

}

void AlgorithmOperateModul::run_FR_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "front_right_0.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[1] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}
}

void AlgorithmOperateModul::run_FC_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "front_center_0.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	call.Execute();
	HObject out_image;
	HTuple center_offset, left_claw_state, right_claw_state;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	center_offset = call.GetOutputCtrlParamTuple("center_offset");
	left_claw_state = call.GetOutputCtrlParamTuple("left_claw_state");
	right_claw_state = call.GetOutputCtrlParamTuple("right_claw_state");

	resultDate[2] = center_offset.D();                                      //左侧最小磨耗
	resultDate[3] = left_claw_state.D();                                    //左侧最小磨耗
	resultDate[4] = right_claw_state.D();                                   //左侧最小磨耗

	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}
}

void AlgorithmOperateModul::run_BL_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "back_left_0.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[5] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}


}

void AlgorithmOperateModul::run_BR_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "back_right_0.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[6] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}


}

void AlgorithmOperateModul::run_BC_0_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "back_center_0.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	call.Execute();
	HObject out_image;
	HTuple center_offset, left_claw_state, right_claw_state;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	center_offset = call.GetOutputCtrlParamTuple("center_offset");
	left_claw_state = call.GetOutputCtrlParamTuple("left_claw_state");
	right_claw_state = call.GetOutputCtrlParamTuple("right_claw_state");

	resultDate[7] = center_offset.D();                                      //左侧最小磨耗
	resultDate[8] = left_claw_state.D();                                    //左侧最小磨耗
	resultDate[9] = right_claw_state.D();                                   //左侧最小磨耗

	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}

}

void AlgorithmOperateModul::run_FL_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "front_left_1.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[10] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}

}

void AlgorithmOperateModul::run_FR_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "front_right_1.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[11] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}
}

void AlgorithmOperateModul::run_FC_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "front_center_1.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	call.Execute();
	HObject out_image;
	HTuple center_offset, left_claw_state, right_claw_state;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	center_offset = call.GetOutputCtrlParamTuple("center_offset");
	left_claw_state = call.GetOutputCtrlParamTuple("left_claw_state");
	right_claw_state = call.GetOutputCtrlParamTuple("right_claw_state");

	resultDate[12] = center_offset.D();                                      //左侧最小磨耗
	resultDate[13] = left_claw_state.D();                                    //左侧最小磨耗
	resultDate[14] = right_claw_state.D();                                   //左侧最小磨耗

	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}
}

void AlgorithmOperateModul::run_BL_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "back_left_1.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[15] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}
}

void AlgorithmOperateModul::run_BR_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "back_right_1.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	HTuple hv_TrainNumber;
	hv_TrainNumber = m_strTrainNumber.toStdString().c_str();
	call.SetInputCtrlParamTuple("TrainNumber", hv_TrainNumber);
	call.Execute();
	HObject out_image;
	HTuple minThick;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	minThick = call.GetOutputCtrlParamTuple("minThick");
	resultDate[16] = minThick.D();                                    //左侧最小磨耗
	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}
}

void AlgorithmOperateModul::run_BC_1_AlgorithmCallBack(QString imagePath, QString m_strTrainNumber, QVector<float> &resultDate)
{
	//具体算法实施
	QFileInfo fileInfo(imagePath.toStdString().c_str());
	if (!fileInfo.isFile())
	{
		return;
	}
	HObject srcImage;
	GenEmptyObj(&srcImage);
	ReadImage(&srcImage, imagePath.toStdString().c_str());
	QString strPath = m_strAllAlgorithmPath + "back_center_1.hdev";
	strPath.replace("/", "\\");
	m_pHProgram->LoadProgram(strPath.toStdString().c_str());
	m_pProcedure->LoadProcedure(*m_pHProgram, "do_pantograph_process");
	HDevProcedureCall call = m_pProcedure->CreateCall();
	call.SetInputIconicParamObject("Image", srcImage);
	call.Execute();
	HObject out_image;
	HTuple center_offset, left_claw_state, right_claw_state;
	GenEmptyObj(&out_image);
	out_image = call.GetOutputIconicParamObject("out_image");
	center_offset = call.GetOutputCtrlParamTuple("center_offset");
	left_claw_state = call.GetOutputCtrlParamTuple("left_claw_state");
	right_claw_state = call.GetOutputCtrlParamTuple("right_claw_state");

	resultDate[17] = center_offset.D();                                      //左侧最小磨耗
	resultDate[18] = left_claw_state.D();                                    //左侧最小磨耗
	resultDate[19] = right_claw_state.D();                                   //左侧最小磨耗

	QStringList strList = imagePath.split("\\");
	strList[strList.length() - 3] = "RES";
	QString strSavePath = "";
	QString strSaveFolder = "";
	for (int i = 0; i < strList.length() - 1; i++)
	{
		strSaveFolder += strList[i] + "\\";
	}
	strSavePath = strSaveFolder + strList[strList.length() - 1];
	QDir dir;
	if (!dir.exists(strSaveFolder))
	{
		dir.mkpath(strSaveFolder);
	}
	HTuple number;
	CountObj(out_image, &number);
	if (number == 0)
	{
		WriteImage(srcImage, "jpg", 0, strSavePath.toStdString().c_str());
	}
	else
	{
		WriteImage(out_image, "jpg", 0, strSavePath.toStdString().c_str());
	}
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