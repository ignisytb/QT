#include <QApplication>
#include <QFile>
#include <QDateTime>
#include <QTextStream>
#include <QDebug>

#include <QFontDatabase>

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

    QFontDatabase::addApplicationFont(":font/COOKIERUN-REGULAR.TTF");

    QFile f(":/style/main.qss");
    if (f.open(QFile::ReadOnly)) {
        app.setStyleSheet(QLatin1String(f.readAll()));
    }

    MainWindow w(1000, 1000, 120);
    w.show();

    return app.exec();
}