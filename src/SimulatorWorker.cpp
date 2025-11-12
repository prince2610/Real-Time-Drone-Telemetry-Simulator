#include "SimulatorWorker.h"
#include "Logger.h"

SimulatorWorker::SimulatorWorker()
    : timer_(new QTimer(this)) {
    timer_->setInterval(500); // 500 ms
    connect(timer_, &QTimer::timeout, this, &SimulatorWorker::onTick);
}

SimulatorWorker::~SimulatorWorker() {
    stop();
}

void SimulatorWorker::setModel(DroneModel* model) {
    model_ = model;
    if (model_) {
        state_ = model_->telemetry(); // start from current model state
    }
}

void SimulatorWorker::setStrategy(std::unique_ptr<MovementStrategy> strat) {
    strategy_ = std::move(strat);
    Logger::instance().log("Strategy set/changed");
}

void SimulatorWorker::setFailure(bool failure) {
    failure_ = failure;
    Logger::instance().log(QString("Failure mode: %1").arg(failure_ ? "ON" : "OFF"));
}

void SimulatorWorker::start() {
    if (!timer_->isActive()) {
        timer_->start();
        Logger::instance().log("Simulation started");
    }
}

void SimulatorWorker::stop() {
    if (timer_->isActive()) {
        timer_->stop();
        Logger::instance().log("Simulation stopped");
    }
}

void SimulatorWorker::onTick() {
    if (!strategy_ || !model_) return;
    strategy_->step(state_, failure_);
    emit ticked(state_);
    // Update model on the GUI
    model_->setTelemetry(state_);
}
