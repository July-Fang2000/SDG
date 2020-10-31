#include "iau_main_form.h"
#include "import_dll_class.h"
#include "tray_menu.h"
#include "..\DealCommon\path_define_file.h"
#include <Windows.h>

#include <QVBoxLayout>
#include <QGridLayout>

#pragma comment(lib, "version.lib")

IAUMainForm::IAUMainForm(QWidget *parent): QWidget(parent)
{
	__setupUI();
	__connectFuntion();
	__reportMsg(QStringLiteral("软件初始化完成"), 0);

}

IAUMainForm::~IAUMainForm()
{
	if (NULL != m_pPasswordForm)
	{
		delete m_pPasswordForm;
	}
	m_pPasswordForm = NULL;

	if (NULL != m_pSystemTrayIcon)
	{
		delete m_pSystemTrayIcon;
	}
	m_pSystemTrayIcon = NULL;

	if (NULL != pSystemTray)
	{
		delete pSystemTray;
	}
	pSystemTray = NULL;

	if (NULL != m_pTableView)
	{
		delete m_pTableView;
	}
	m_pTableView = NULL;

	if (NULL != m_pTableModel)
	{
		delete m_pTableModel;
	}
	m_pSetBtn = NULL;

	if (NULL != m_pSetBtn)
	{
		delete m_pSetBtn;
	}
	m_pSetBtn = NULL;

	if (NULL != m_pModelBtn)
	{
		delete m_pModelBtn;
	}
	m_pModelBtn = NULL;

	if (NULL != m_pSimuBtn)
	{
		delete m_pSimuBtn;
	}
	m_pSimuBtn = NULL;

	if (NULL != m_pCalibBtn)
	{
		delete m_pCalibBtn;
	}
	m_pCalibBtn = NULL;

	if (NULL != m_pMP1_Front)
	{
		delete m_pMP1_Front;
	}
	m_pMP1_Front = NULL;

	if (NULL != m_pMP1_Back)
	{
		delete m_pMP1_Back;
	}
	m_pMP1_Back = NULL;

	if (NULL != m_pMP2_Front)
	{
		delete m_pMP2_Front;
	}
	m_pMP2_Front = NULL;

	if (NULL != m_pMP2_Back)
	{
		delete m_pMP2_Back;
	}
	m_pMP2_Back = NULL;

	if (NULL != m_pSimulateUI)
	{
		delete m_pSimulateUI;
	}
	m_pSimulateUI = NULL;

}

void IAUMainForm::__setupUI()
{
	SetGlobalParamPath(QApplication::applicationDirPath());
	this->setMinimumSize(1200, 800);

	QImage *mainImage = new QImage();
	mainImage->load(":/image/yunda.ico");
	QIcon mainFormIcon(QPixmap::fromImage(*mainImage));
	this->setWindowIcon(mainFormIcon);
	QString processName = "IAU V" + __getAppVersion();
	this->setWindowTitle(processName);
	m_pSystemTrayIcon = new QSystemTrayIcon(this);
	m_pSystemTrayIcon->setToolTip(this->windowTitle());
	m_pSystemTrayIcon->setIcon(mainFormIcon);
	TrayMenu *m_pTrayMenu = new TrayMenu();

	// 设置系统托盘的上下文菜单
	m_pSystemTrayIcon->setContextMenu(m_pTrayMenu);

	// 连接信号槽
	connect(m_pTrayMenu, SIGNAL(closeWindow()), this, SLOT(close()));
	connect(m_pSystemTrayIcon, SIGNAL(activated(QSystemTrayIcon::ActivationReason)), this, SLOT(onActivated(QSystemTrayIcon::ActivationReason)));
	m_pSystemTrayIcon->show();

	QSplitter *m_pSplitter = new QSplitter(Qt::Horizontal, 0);
	QSplitter *m_pSplitterLeft = new QSplitter(Qt::Horizontal, m_pSplitter);
	QSplitter *m_pSplitterRight = new QSplitter(Qt::Horizontal, m_pSplitter);

	QVBoxLayout *m_pVBoxLayoutOrin = new QVBoxLayout();
	QHBoxLayout *m_pHBoxLayoutOrin1 = new QHBoxLayout();
	QVBoxLayout *m_pVBoxLayoutOrin2 = new QVBoxLayout();

	this->setLayout(m_pVBoxLayoutOrin);
	m_pVBoxLayoutOrin->addLayout(m_pHBoxLayoutOrin1);
	m_pVBoxLayoutOrin2->addWidget(m_pSplitter);
	m_pVBoxLayoutOrin->addLayout(m_pVBoxLayoutOrin2);

	QLabel *m_pImageLable = new QLabel();
	QImage *img = new QImage();
	img->load(":image/yunda.png");
	m_pImageLable->setPixmap(QPixmap::fromImage(*img));
	m_pHBoxLayoutOrin1->addWidget(m_pImageLable);
	m_pVBoxLayoutOrin->setStretchFactor(m_pHBoxLayoutOrin1, 1);
	m_pVBoxLayoutOrin->setStretchFactor(m_pVBoxLayoutOrin2, 100);

	QLabel *m_pTitleLabel = new QLabel();
	m_pTitleLabel->setText(QStringLiteral("图 像 分 析 系 统（IAU）"));
	m_pTitleLabel->setAlignment(Qt::AlignCenter);

	QFont *m_pLabelFont = new QFont();
	m_pLabelFont->setBold(true);
	m_pLabelFont->setPixelSize(30);
	m_pTitleLabel->setFont(*m_pLabelFont);
	m_pHBoxLayoutOrin1->addWidget(m_pTitleLabel);
	QLabel *m_pTitleLabelRight = new QLabel();
	m_pHBoxLayoutOrin1->addWidget(m_pTitleLabelRight);
	m_pHBoxLayoutOrin1->setStretchFactor(m_pImageLable, 1);
	m_pHBoxLayoutOrin1->setStretchFactor(m_pTitleLabel, 3);
	m_pHBoxLayoutOrin1->setStretchFactor(m_pTitleLabelRight, 1);

	m_pSplitter->setStretchFactor(0, 4);
	m_pSplitter->setStretchFactor(1, 3);

	m_pLabelFont->setPixelSize(25);
	QGridLayout *m_pGLayout = new QGridLayout();
	m_pSetBtn = new QPushButton();
	m_pSetBtn->setObjectName(QStringLiteral("setBtn"));
	m_pSetBtn->setText(QStringLiteral("设置"));
	m_pSetBtn->setFont(*m_pLabelFont);

	m_pSimuBtn = new QPushButton();
	m_pSimuBtn->setObjectName(QStringLiteral("SimuBtn"));
	m_pSimuBtn->setText(QStringLiteral("模拟"));
	m_pSimuBtn->setFont(*m_pLabelFont);

	m_pModelBtn = new QPushButton();
	m_pModelBtn->setObjectName(QStringLiteral("modelBtn"));
	m_pModelBtn->setText(QStringLiteral("建模"));
	m_pModelBtn->setFont(*m_pLabelFont);

	m_pCalibBtn = new QPushButton();
	m_pCalibBtn->setObjectName(QStringLiteral("exitBtn"));
	m_pCalibBtn->setText(QStringLiteral("标定"));
	m_pCalibBtn->setFont(*m_pLabelFont);


	m_pGLayout->addWidget(m_pSetBtn, 0, 0);
	m_pGLayout->addWidget(m_pSimuBtn, 0, 1);
	m_pGLayout->addWidget(m_pModelBtn, 1, 0);
	m_pGLayout->addWidget(m_pCalibBtn, 1, 1);
	m_pTableView = new QTableView();

	QWidget *m_pRightWidget = new QWidget();
	QVBoxLayout *m_pVBoxLayout = new QVBoxLayout();
	QLabel *m_pLabelTrain = new QLabel();
	m_pLabelTrainNum = new QLabel();
	m_pLabelTrainNum->setAlignment(Qt::AlignLeft);
	m_pLabelTrain->setText(QStringLiteral("过车流水号："));
	m_pLabelFont->setBold(true);
	m_pLabelFont->setPixelSize(20);
	m_pLabelTrain->setFont(*m_pLabelFont);
	m_pLabelTrainNum->setFont(*m_pLabelFont);
	QHBoxLayout *m_pTrainLabelLayout = new QHBoxLayout();
	m_pTrainLabelLayout->addWidget(m_pLabelTrain);
	m_pTrainLabelLayout->addWidget(m_pLabelTrainNum);
	m_pTrainLabelLayout->setStretchFactor(m_pLabelTrain, 1);
	m_pTrainLabelLayout->setStretchFactor(m_pLabelTrainNum, 100);

	m_pVBoxLayout->addLayout(m_pTrainLabelLayout);
	m_pVBoxLayout->addWidget(m_pTableView);
	m_pVBoxLayout->addLayout(m_pGLayout);
	m_pRightWidget->setLayout(m_pVBoxLayout);
	m_pSplitterRight->addWidget(m_pRightWidget);
	m_pRightWidget->setContentsMargins(0, 0, 0, 0);
	m_pVBoxLayout->setContentsMargins(0, 0, 0, 0);
	__initialTableView();

	QWidget *m_pLeftWidget = new QWidget();
	m_pLeftWidget->setMinimumSize(200, 200);
	QGridLayout *m_pGridLayout1 = new QGridLayout();
	m_pLeftWidget->setLayout(m_pGridLayout1);
	m_pSplitterLeft->addWidget(m_pLeftWidget);
	m_pLeftWidget->setContentsMargins(0, 0, 0, 0);

	m_pMP1_Front = new SingleImageShowModul("MP1_FRONT");
	m_pMP1_Back = new SingleImageShowModul("MP1_BACK");
	m_pMP2_Front = new SingleImageShowModul("MP2_FRONT");
	m_pMP2_Back = new SingleImageShowModul("MP2_BACK");


	m_pGridLayout1->addWidget(m_pMP1_Front, 0, 0);
	m_pGridLayout1->addWidget(m_pMP1_Back, 0, 1);
	m_pGridLayout1->addWidget(m_pMP2_Front, 1, 0);
	m_pGridLayout1->addWidget(m_pMP2_Back, 1, 1);


	m_pGridLayout1->setContentsMargins(0, 0, 0, 0);
	m_pGridLayout1->setSpacing(0);

	QFont m_Font = this->font();
	m_Font.setPixelSize(15);
	this->setFont(m_Font);

}

void IAUMainForm::__initialTableView()
{
	//准备数据模型
	m_pTableModel = new QStandardItemModel();
	m_pTableModel->setHorizontalHeaderItem(0, new QStandardItem(QStringLiteral("时间")));
	m_pTableModel->setHorizontalHeaderItem(1, new QStandardItem(QStringLiteral("内容")));

	//利用setModel()方法将数据模型与QTableView绑定
	m_pTableView->setModel(m_pTableModel);
	m_pTableView->verticalHeader()->hide();
	m_pTableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
	m_pTableView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
	m_pTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
	m_pTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

}

void IAUMainForm::__reportMsg(QString msg, int alamFlag)
{
	QDateTime current_time = QDateTime::currentDateTime();
	QString strTime = current_time.toString("yyyy-MM-dd hh:mm:ss:zzz");
	QList<QStandardItem *> m_Standard = QList<QStandardItem *>() << new QStandardItem(strTime) << new QStandardItem(msg);
	m_pTableModel->appendRow(m_Standard);
	int tableViewCount = m_pTableView->model()->rowCount();
	if (1 == alamFlag)
	{
		m_pTableModel->item(tableViewCount - 1, 0)->setForeground(QBrush(QColor(255, 0, 0)));
		m_pTableModel->item(tableViewCount - 1, 1)->setForeground(QBrush(QColor(255, 0, 0)));
	}

	if (tableViewCount > 500)
	{
		m_pTableView->model()->removeRow(0);
	}
	m_pTableView->scrollToBottom();
	LogHelper *logHelper = ImportDllClass::GetInstance()->m_pLogHelper;
	logHelper->writeError("Logic", msg);
	qApp->processEvents();
}

void IAUMainForm::__connectFuntion()
{
	connect(m_pTableView, SIGNAL(doubleClicked(const QModelIndex &)), this, SLOT(__useNotepadShowLog(const QModelIndex &)));
	m_pMainLogic = ImportDllClass::GetInstance()->m_pMainLogic;
	connect(m_pMainLogic, SIGNAL(mainLogicSendMsg(QString, int)), this, SLOT(__reportMsg(QString, int)));
	connect(m_pMainLogic, SIGNAL(mainLogicSendTrainNum(QString)), this, SLOT(__reportTrainNum(QString)));
	connect(m_pMainLogic, SIGNAL(mainLogicShowImage(QString, QString, QString, int)), this, SLOT(__showAlgorithmImage(QString, QString, QString, int)));
	m_pMainLogic->initialConnection();
	connect(m_pSimuBtn, SIGNAL(clicked()), this, SLOT(__simulateBtnClicked()));

}

void IAUMainForm::__useNotepadShowLog(const QModelIndex &Index)
{
	if (Index.isValid())
	{
		QAbstractItemModel* m = (QAbstractItemModel *)Index.model();
		QModelIndex x = m->index(Index.row(), 0);
		QString s = x.data().toString();
		QStringList sl0 = s.split(" ");
		QStringList sl1 = sl0[1].split(":");
		QString logPath = QCoreApplication::applicationDirPath() + "\\Log\\" + sl0[0] + "\\" + sl1[0] + "\\Logic.log";
		logPath.replace("/", "\\");
		QProcess *notepadProc = new QProcess();
		QStringList qsl;
		qsl.append(logPath);
		notepadProc->start("notepad.exe", qsl);
	}
}

// 激活系统托盘
void IAUMainForm::onActivated(QSystemTrayIcon::ActivationReason reason)
{
	switch (reason)
	{
		// 单击托盘显示窗口
	case QSystemTrayIcon::Trigger:
	{
		if (this->windowState() == Qt::WindowMinimized)
		{
			this->showMaximized();
			this->raise();
			this->activateWindow();
			this->setWindowState(Qt::WindowMaximized);
		}
		else
		{
			this->showMinimized();
			this->raise();
			this->activateWindow();
			this->setWindowState(Qt::WindowMinimized);
		}
		break;
	}
	// 双击
	case QSystemTrayIcon::DoubleClick:
	{
		// ...
		break;
	}
	default:
		break;
	}
}

void IAUMainForm::closeEvent(QCloseEvent *event)
{
	if (m_bIsCloseWindow)
	{
		m_bAllThreadNeadRun = false;
		if (NULL != m_pSimulateUI)
		{
			delete m_pSimulateUI;
		}
		m_pSimulateUI = NULL;
		event->accept();
	}
	else
	{
		if (m_pPasswordForm == NULL)
		{
			m_pPasswordForm = new PasswordForm();
			connect(m_pPasswordForm, SIGNAL(confirmPassword()), this, SLOT(__quitApp()));
			m_pPasswordForm->setWindowModality(Qt::ApplicationModal);
		}
		m_pPasswordForm->show();
		m_pPasswordForm->topLevelWidget();
		event->ignore();
	}

}

void IAUMainForm::__quitApp()
{
	m_bIsCloseWindow = true;
	this->close();
}

QString IAUMainForm::__getAppVersion()
{

	std::string r = "";
	TCHAR exepath[MAX_PATH] = { 0 };
	DWORD dwRet = GetModuleFileName(NULL, exepath, MAX_PATH);

	UINT sz = GetFileVersionInfoSize(exepath, 0);
	if (sz != 0) {
		r.resize(sz, 0);
		char *pBuf = NULL;
		pBuf = new char[sz];
		VS_FIXEDFILEINFO *pVsInfo;
		if (GetFileVersionInfo(exepath, 0, sz, pBuf)) {
			if (VerQueryValue(pBuf, L"\\", (void **)&pVsInfo, &sz)) {
				sprintf(pBuf, "%d.%d.%d.%d", HIWORD(pVsInfo->dwFileVersionMS), LOWORD(pVsInfo->dwFileVersionMS), HIWORD(pVsInfo->dwFileVersionLS), LOWORD(pVsInfo->dwFileVersionLS));
				r = pBuf;
			}
		}
		delete pBuf;
	}

	return QString::fromStdString(r);

}

void IAUMainForm::__reportTrainNum(QString strTrainNum)
{
	m_pLabelTrainNum->setText(strTrainNum);
	qApp->processEvents();
}

void IAUMainForm::__simulateBtnClicked()
{
	m_pSimulateUI =  SimulateTriggerUI::getInstance();
	m_pSimulateUI->showNormal();
	m_pSimulateUI->activateWindow();
	m_pSimulateUI->getAllSimuData();

}

void IAUMainForm::__showAlgorithmImage(QString image1, QString image2, QString image3, int flag)
{
	switch (flag)
	{
	case 1:
		m_pMP1_Front->showImage(image1, image2, image3);
		break;
	case 2:
		m_pMP1_Back->showImage(image1, image2, image3);
		break;
	case 3:
		m_pMP2_Front->showImage(image1, image2, image3);
		break;
	case 4:
		m_pMP2_Back->showImage(image1, image2, image3);
		break;
	}
	qApp->processEvents();
}