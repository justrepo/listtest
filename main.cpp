#include "Listtest.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication EditorApp(argc, argv);
    Listtest listtest;
    listtest.show();

    return QApplication::exec();
}