#pragma once
#include <QObject>
#include "Telemetry.h"

class DroneModel : public QObject {
    Q_OBJECT
public:
    explicit DroneModel(QObject* parent = nullptr);

    Telemetry telemetry() const;
    void setTelemetry(const Telemetry& t);

signals:
    void telemetryUpdated(const Telemetry& t);

private:
    Telemetry t_;
};
