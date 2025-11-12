#include "DroneModel.h"

DroneModel::DroneModel(QObject* parent) : QObject(parent) {}

Telemetry DroneModel::telemetry() const { return t_; }

void DroneModel::setTelemetry(const Telemetry& t) {
    t_ = t;
    emit telemetryUpdated(t_);
}
