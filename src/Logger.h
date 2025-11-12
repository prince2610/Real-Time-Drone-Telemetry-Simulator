#pragma once
#include <QString>
#include <QFile>
#include <QMutex>

class Logger {
public:
    static Logger& instance();

    void log(const QString& msg);

private:
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    QFile file_;
    QMutex mutex_;
};
