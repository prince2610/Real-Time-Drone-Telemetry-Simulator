#include "Logger.h"
#include <QDateTime>
#include <QTextStream>
#include <QDebug>

Logger& Logger::instance() {
    static Logger inst;
    return inst;
}

Logger::Logger() : file_("app.log") {
    file_.open(QIODevice::Append | QIODevice::Text);
}

Logger::~Logger() {
    if (file_.isOpen()) file_.close();
}

void Logger::log(const QString& msg) {
    QMutexLocker lock(&mutex_);
    const QString line = QString("[%1] %2")
        .arg(QDateTime::currentDateTime().toString(Qt::ISODate))
        .arg(msg);
    if (file_.isOpen()) {
        QTextStream ts(&file_);
        ts << line << "\n";
        ts.flush();
    }
    qDebug().noquote() << line;
}
