#pragma once

#include <QtWidgets>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>


class SimulateTriggerUI : public QWidget
{
	Q_OBJECT

public:
	SimulateTriggerUI(QWidget *parent = Q_NULLPTR);
	~SimulateTriggerUI();

	static SimulateTriggerUI* getInstance();

private:
	void __setupUI();
	void __initialTableView();


private:
	QTableView *m_pTableView = NULL;
	QStandardItemModel *m_pTableModel = NULL;

	static SimulateTriggerUI *_instance;

};
