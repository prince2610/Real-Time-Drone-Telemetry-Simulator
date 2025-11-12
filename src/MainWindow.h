#pragma once
#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QCheckBox>
#include <QThread>
#include "DroneModel.h"
#include "SimulatorWorker.h"
#include "SimulatorFactory.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onTelemetry(const Telemetry& t);
    void onStart();
    void onStop();
    void onStrategyChanged(int idx);
    void onFailureToggled(bool on);

private:
    void setupUi();

    QLabel *id_, *lat_, *lon_, *alt_, *hdg_, *spd_, *bat_, *gps_;
    QPushButton *startBtn_, *stopBtn_;
    QComboBox *strategyBox_;
    QCheckBox *failureBox_;

    DroneModel model_;
    QThread workerThread_;
    SimulatorWorker *worker_ = nullptr;
};
