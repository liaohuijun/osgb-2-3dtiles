#include "Osgb23DTiles.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	Osgb23DTiles w;
	w.show();
	return a.exec();
}
