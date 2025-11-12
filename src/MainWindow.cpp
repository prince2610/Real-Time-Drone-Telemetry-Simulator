#include "MainWindow.h"
#include <QGridLayout>
#include <QWidget>
#include <QVariant>

#include "Logger.h"

static QString gpsToText(GpsFix f) {
    switch (f) {
        case GpsFix::NoFix: return "No Fix";
        case GpsFix::Fix2D: return "2D";
        case GpsFix::Fix3D: return "3D";
    }
    return "Unknown";
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setupUi();

    // use move to thread
    worker_ = new SimulatorWorker();
    worker_->moveToThread(&workerThread_);
    worker_->setModel(&model_);
    // default strategy
    worker_->setStrategy(SimulatorFactory::create("Random Walk"));

    connect(&model_, &DroneModel::telemetryUpdated, this, &MainWindow::onTelemetry);
    connect(this, &MainWindow::destroyed, &workerThread_, &QThread::quit);

    // start/stop clicked to worker
    connect(startBtn_, &QPushButton::clicked, this, &MainWindow::onStart);
    connect(stopBtn_, &QPushButton::clicked, this, &MainWindow::onStop);
    connect(strategyBox_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onStrategyChanged);
    connect(failureBox_, &QCheckBox::toggled, this, &MainWindow::onFailureToggled);

    //  thread event loop start
    workerThread_.start();
}

MainWindow::~MainWindow() {
    if (worker_) {
        QMetaObject::invokeMethod(worker_, "stop", Qt::QueuedConnection);
        workerThread_.quit();
        workerThread_.wait();
        worker_->deleteLater();
        worker_ = nullptr;
    }
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* lay = new QGridLayout(central);

    id_ = new QLabel("DR-001");
    lat_ = new QLabel("-");
    lon_ = new QLabel("-");
    alt_ = new QLabel("-");
    hdg_ = new QLabel("-");
    spd_ = new QLabel("-");
    bat_ = new QLabel("-");
    gps_ = new QLabel("-");

    startBtn_ = new QPushButton("Start");
    stopBtn_ = new QPushButton("Stop");
    strategyBox_ = new QComboBox();
    strategyBox_->addItems({"Random Walk", "Hover"});
    failureBox_ = new QCheckBox("Simulate Failure");

    int r = 0;
    lay->addWidget(new QLabel("<b>Drone ID</b>"), r, 0);
    lay->addWidget(id_, r++, 1);

    lay->addWidget(new QLabel("Latitude"), r, 0);
    lay->addWidget(lat_, r++, 1);

    lay->addWidget(new QLabel("Longitude"), r, 0);
    lay->addWidget(lon_, r++, 1);

    lay->addWidget(new QLabel("Altitude (m)"), r, 0);
    lay->addWidget(alt_, r++, 1);

    lay->addWidget(new QLabel("Heading (deg)"), r, 0);
    lay->addWidget(hdg_, r++, 1);

    lay->addWidget(new QLabel("Speed (m/s)"), r, 0);
    lay->addWidget(spd_, r++, 1);


    lay->addWidget(new QLabel("Battery (%)"), r, 0);
    lay->addWidget(bat_, r++, 1);

    lay->addWidget(new QLabel("GPS Fix"), r, 0);
    lay->addWidget(gps_, r++, 1);

    lay->addWidget(strategyBox_, r, 0);
    lay->addWidget(failureBox_, r++, 1);

    lay->addWidget(startBtn_, r, 0);
    lay->addWidget(stopBtn_, r++, 1);

    setCentralWidget(central);
    setWindowTitle("Drone Telemetry Simulator");
    resize(420, 360);
}

void MainWindow::onTelemetry(const Telemetry& t) {
    id_->setText(t.droneId);
    lat_->setText(QString::number(t.latitude, 'f', 6));
    lon_->setText(QString::number(t.longitude, 'f', 6));
    alt_->setText(QString::number(t.altitude, 'f', 1));
    hdg_->setText(QString::number(t.headingDeg, 'f', 1));
    spd_->setText(QString::number(t.speedMps, 'f', 2));
    bat_->setText(QString::number(t.batteryPercent));
    gps_->setText(gpsToText(t.gpsFix));
}

void MainWindow::onStart() {
    Logger::instance().log("Pressed Start");
    QMetaObject::invokeMethod(worker_, "start", Qt::QueuedConnection);
}

void MainWindow::onStop() {
    Logger::instance().log("Pressed Stop");
    QMetaObject::invokeMethod(worker_, "stop", Qt::QueuedConnection);
}

void MainWindow::onStrategyChanged(int idx) {
    const QString s = strategyBox_->itemText(idx);
    auto strat = SimulatorFactory::create(s);
    QMetaObject::invokeMethod(worker_, [w=worker_, st=std::move(strat)]() mutable {
        w->setStrategy(std::move(st));
    }, Qt::QueuedConnection);
}

void MainWindow::onFailureToggled(bool on) {
    QMetaObject::invokeMethod(worker_, [w=worker_, on]() {
        w->setFailure(on);
    }, Qt::QueuedConnection);
}
