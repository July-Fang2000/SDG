#include "iau_main_form.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
	a.setStyle(QStyleFactory::create("Fusion"));
	IAUMainForm w;
    w.showMaximized();
    return a.exec();
}
