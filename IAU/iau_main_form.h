#pragma once

#include <QtWidgets>
#include <QObject>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QLabel>

#include "single_image_show_modul.h"

#include "password_form.h"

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

signals:
	void mainFormClosedSignal();


private:
	QSystemTrayIcon *m_pSystemTrayIcon;
	QSystemTrayIcon *pSystemTray;
	PasswordForm *m_pPasswordForm;
	QTableView *m_pTableView;
	QStandardItemModel *m_pTableModel;
	bool m_bIsCloseWindow;

	QPushButton *m_pSetBtn;
	QPushButton *m_pSimuBtn;
	QPushButton *m_pModelBtn;
	QPushButton *m_pCalibBtn;
	QLabel *m_pLabelTrainNum;

	//begin 声明显示控件，根据实际列车弓的数量而定
	SingleImageShowModul *m_pMP1_Front;
	SingleImageShowModul *m_pMP1_Back;
	SingleImageShowModul *m_pMP2_Front;
	SingleImageShowModul *m_pMP2_Back;
	//end


};
