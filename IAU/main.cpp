#include "iau_main_form.h"
#include <QtWidgets/QApplication>
#include <QSharedMemory>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	a.setStyle(QStyleFactory::create("Fusion"));

	QSharedMemory shared_memory;
	shared_memory.setKey(QString("YUNDA-IAU"));//设置固定共享内存段的key值
	if (shared_memory.attach())   //尝试将进程附加到该共享内存段
	{
		return 0;
	}

	if (shared_memory.create(1)) //创建1byte的共享内存段
	{
		IAUMainForm w;
		w.showMaximized();
		return a.exec();
	}
	return 0;
}
