#include <QApplication>
#include <QFile>
#include <QDateTime>
#include <QTextStream>
#include <QDebug>

#include "MainWindow.h"

void logHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg) {
    static QFile logFile("debug_log.txt");
    if (!logFile.isOpen()) {
        logFile.open(QIODevice::Append | QIODevice::Text);
    }

    QTextStream out(&logFile);
    out << QDateTime::currentDateTime().toString("[yyyy-MM-dd hh:mm:ss]") << msg << Qt::endl;
}

int main(int argc, char* argv[]) {
	qInstallMessageHandler(logHandler);
	QApplication app(argc, argv);

	MainWindow mainwindow(1000, 1000, 120);
	mainwindow.show();

	return app.exec();
}