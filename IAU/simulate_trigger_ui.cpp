#include "simulate_trigger_ui.h"

SimulateTriggerUI::SimulateTriggerUI(QWidget *parent)
	: QWidget(parent)
{ 
	__setupUI();
}

SimulateTriggerUI::~SimulateTriggerUI()
{
	if (NULL != m_pTableView)
	{
		delete m_pTableView;
	}
	m_pTableView = NULL;

	if (NULL != m_pTableModel)
	{
		delete m_pTableModel;
	}
	m_pTableModel = NULL;
}

void SimulateTriggerUI::__setupUI()
{
	QFont font;
	font.setBold(false);
	font.setPixelSize(15);
	this->setFont(font);
	this->resize(QSize(480, 360));
	this->setMinimumSize(QSize(400, 300));
	QPoint m_point;
	QRect rect = QApplication::desktop()->availableGeometry(); 
	m_point.setX(rect.width() - width()- 20);
	m_point.setY(rect.height() - height()-35);
	move(m_point.x(), m_point.y());

	QImage *mainImage = new QImage();
	mainImage->load(":/image/simu.net.ico");
	QIcon mainFormIcon(QPixmap::fromImage(*mainImage));
	this->setWindowIcon(mainFormIcon);
	this->setWindowTitle(QStringLiteral("Ä£Äâ´¥·¢"));


}

SimulateTriggerUI* SimulateTriggerUI::_instance = NULL;
SimulateTriggerUI* SimulateTriggerUI::getInstance()
{
	if (NULL == _instance)
	{
		_instance = new SimulateTriggerUI();
	}
	return _instance;
}