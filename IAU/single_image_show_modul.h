#pragma once

#include <QtWidgets>
#include "pixture_ui.h"
#include <QLineEdit>

class SingleImageShowModul : public QWidget
{
	Q_OBJECT

public:
	SingleImageShowModul(QString strFormName,QWidget *parent=Q_NULLPTR);
	~SingleImageShowModul();

	void showImage(QString image1Path, QString image2Path, QString image3Path);
	
private:
	void __setupUI();
private:
	QString m_strFormName;
	QLineEdit *m_pShowStateEdit;
	PixtureUI *m_pWholeImgPicUI;
	PixtureUI *m_pLeftImgPicUI;
	PixtureUI *m_pRightImgPicUI;

};
