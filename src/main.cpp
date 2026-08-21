#include "gui/mainwindow.h"

#include <unistd.h>
#include <sys/types.h>

#include <QApplication>
#include <QMessageBox>

#include <QRegularExpression>
#include <QDebug>
#include "utility/logdatarow.h"

int main(int argc, char *argv[])
{
    qDebug() << "PARSING EXPRESSION:" << Qt::endl << LogParseConstants::LOGFORMAT_REGEXP.toUtf8().data() << Qt::endl << "==============";

    QApplication a(argc, argv);
    a.setApplicationDisplayName(PROJECT_NAME_STRING);

    if (geteuid() != 0) {
        QMessageBox::critical(nullptr, "Error", "Program must run under sudo permissions");
        return -1;
    }

    MainWindow w;
    w.show();

    return a.exec();
}
