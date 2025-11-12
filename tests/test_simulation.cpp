#include <QtTest/QtTest>
#include "Telemetry.h"
#include "Strategies.h"

class SimTests : public QObject {
    Q_OBJECT
private slots:
    void failureDrainsBatteryFaster();
    void failureDropsGpsFix();
    void randomWalkVaryingHeading();
};

void SimTests::failureDrainsBatteryFaster() {
    Telemetry a, b;
    a.batteryPercent = b.batteryPercent = 100;
    HoverStrategy hover;
    // simulate 5 steps normal vs failure
    for (int i=0;i<5;i++) hover.step(a, false);
    for (int i=0;i<5;i++) hover.step(b, true);
    QVERIFY(b.batteryPercent < a.batteryPercent);
}

void SimTests::failureDropsGpsFix() {
    Telemetry t;
    t.gpsFix = GpsFix::Fix3D;
    HoverStrategy hover;
    hover.step(t, true);
    QCOMPARE(t.gpsFix, GpsFix::NoFix);
}

void SimTests::randomWalkVaryingHeading() {
    Telemetry t;
    t.headingDeg = 0;
    RandomWalkStrategy rw;
    double h0 = t.headingDeg;
    for (int i=0;i<10;i++) rw.step(t, false);
    QVERIFY(fmod(t.headingDeg - h0 + 360.0, 360.0) != 0.0); // changed
}

QTEST_APPLESS_MAIN(SimTests)
#include "test_simulation.moc"
