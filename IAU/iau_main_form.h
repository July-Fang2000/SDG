#pragma once

#include <QtWidgets>
#include <QObject>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QLabel>

#include "single_image_show_modul.h"

#include "password_form.h"
#include "..\DealLogic\main_logic_tcp.h"
#include "simulate_trigger_ui.h"

class IAUMainForm : public QWidget
{
	Q_OBJECT

public:
	IAUMainForm(QWidget *parent=Q_NULLPTR);
	~IAUMainForm();

private:
	void __setupUI();
	QString __getAppVersion();
	void closeEvent(QCloseEvent *event);
	void __connectFuntion();
	void __initialTableView();

	private slots:
	void onActivated(QSystemTrayIcon::ActivationReason reason);
	void __quitApp();
	void __useNotepadShowLog(const QModelIndex &Index);
	void __reportMsg(QString msg, int alamFlag);
	void __reportTrainNum(QString strTrainNum);
	void __simulateBtnClicked();
	void __showAlgorithmImage(QString image1, QString image2, QString image3, int flag);


private:
	QSystemTrayIcon *m_pSystemTrayIcon = NULL;
	QSystemTrayIcon *pSystemTray = NULL;
	PasswordForm *m_pPasswordForm = NULL;
	QTableView *m_pTableView = NULL;
	QStandardItemModel *m_pTableModel = NULL;
	bool m_bIsCloseWindow = false;
	MainLogicTcp *m_pMainLogic = NULL;
	SimulateTriggerUI *m_pSimulateUI = NULL;

	QPushButton *m_pSetBtn = NULL;
	QPushButton *m_pSimuBtn = NULL;
	QPushButton *m_pModelBtn = NULL;
	QPushButton *m_pCalibBtn = NULL;
	QLabel *m_pLabelTrainNum = NULL;

	//begin 声明显示控件，根据实际列车弓的数量而定
	SingleImageShowModul *m_pMP1_Front = NULL;
	SingleImageShowModul *m_pMP1_Back = NULL;
	SingleImageShowModul *m_pMP2_Front = NULL;
	SingleImageShowModul *m_pMP2_Back = NULL;
	//end


};
