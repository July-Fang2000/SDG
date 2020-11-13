#include "single_image_show_modul.h"
#include <QTabWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileInfo>

SingleImageShowModul::SingleImageShowModul(QString strFormName, QWidget *parent): QWidget(parent)
{
	m_strFormName = strFormName;
	m_pWholeImgPicUI = new PixtureUI();
	m_pLeftImgPicUI = new PixtureUI();
	m_pRightImgPicUI = new PixtureUI();
	__setupUI();
}

SingleImageShowModul::~SingleImageShowModul()
{
	if (NULL != m_pWholeImgPicUI)
	{
		delete m_pWholeImgPicUI;
	}
	m_pWholeImgPicUI = NULL;
	if (NULL != m_pLeftImgPicUI)
	{
		delete m_pLeftImgPicUI;
	}
	m_pLeftImgPicUI = NULL;
	if (NULL != m_pRightImgPicUI)
	{
		delete m_pRightImgPicUI;
	}
	m_pRightImgPicUI = NULL;
}

void SingleImageShowModul::__setupUI()
{
	QFont font = this->font();
	font.setPointSize(15);
	this->setFont(font);
	QLabel *m_pLabel1 = new QLabel();
	m_pLabel1->setText(m_strFormName.toLocal8Bit());
	m_pShowStateEdit = new QLineEdit();
	m_pShowStateEdit->setEnabled(false);
	m_pShowStateEdit->setStyleSheet("background-color:rgba(255,0,0,255)");
	m_pShowStateEdit->setMaximumWidth(20);
	QLabel *m_pLabel2 = new QLabel();
	QHBoxLayout *m_pHBoxLayout1 = new QHBoxLayout();
	m_pHBoxLayout1->addWidget(m_pLabel1);
	m_pHBoxLayout1->addWidget(m_pShowStateEdit);
	m_pHBoxLayout1->addWidget(m_pLabel2);
	m_pHBoxLayout1->setStretchFactor(m_pLabel2, 100);
	QTabWidget *m_pTabWidget = new QTabWidget();
	m_pTabWidget->addTab(m_pWholeImgPicUI, QStringLiteral("ÍêÕûÍ¼"));
	m_pTabWidget->addTab(m_pLeftImgPicUI, QStringLiteral("×ó²àÍ¼"));
	m_pTabWidget->addTab(m_pRightImgPicUI, QStringLiteral("ÓÒ²àÍ¼"));

	QVBoxLayout *m_pVBoxLayout = new QVBoxLayout();
	m_pVBoxLayout->addLayout(m_pHBoxLayout1);
	m_pVBoxLayout->addWidget(m_pTabWidget);
	m_pVBoxLayout->setContentsMargins(0, 0, 0, 0);
	this->setLayout(m_pVBoxLayout);
}

void SingleImageShowModul::showImage(QString imageWholePath, QString imageLeftPath, QString imageRightPath)
{
	QFileInfo fileInfo1(imageWholePath), fileInfo2(imageLeftPath), fileInfo3(imageRightPath);
	
	if (!fileInfo1.isFile() || !fileInfo2.isFile() || !fileInfo3.isFile())
	{
		m_pShowStateEdit->setStyleSheet("background-color:rgba(255,0,0,255)");
	}
	else
	{
		m_pShowStateEdit->setStyleSheet("background-color:rgba(0,255,0,255)");
	}
	if (fileInfo1.isFile())
	{
		QImage img(imageWholePath);
		m_pWholeImgPicUI->showImage(img);
	}
	else
	{
		QImage img(100, 100, QImage::Format_Invalid);
		m_pWholeImgPicUI->showImage(img);
	}
	if (fileInfo2.isFile())
	{
		QImage img(imageLeftPath);
		m_pLeftImgPicUI->showImage(img);
	}
	else
	{
		QImage img(100, 100, QImage::Format_Invalid);
		m_pLeftImgPicUI->showImage(img);
	}
	if (fileInfo3.isFile())
	{
		QImage img(imageRightPath);
		m_pRightImgPicUI->showImage(img);
	}
	else
	{
		QImage img(100, 100, QImage::Format_Invalid);
		m_pRightImgPicUI->showImage(img);
	}


}