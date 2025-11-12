#pragma once
#include <QObject>
#include <QTimer>
#include <QThread>
#include <memory>
#include "DroneModel.h"
#include "Simulator.h"

class SimulatorWorker : public QObject {
    Q_OBJECT
public:
    SimulatorWorker();
    ~SimulatorWorker();

    void setModel(DroneModel* model);
    void setStrategy(std::unique_ptr<MovementStrategy> strat);
    void setFailure(bool failure);

public slots:
    void start();
    void stop();

signals:
    void ticked(const Telemetry& t);

private slots:
    void onTick();

private:
    QTimer* timer_;
    std::unique_ptr<MovementStrategy> strategy_;
    DroneModel* model_ = nullptr; // not owned
    bool failure_ = false;
    Telemetry state_;
};
