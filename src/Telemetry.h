#pragma once
#include <QString>
#include <QtGlobal>

enum class GpsFix {
    NoFix = 0,
    Fix2D = 1,
    Fix3D = 2
};

struct Telemetry {
    QString droneId = "DR-001";
    double latitude = 12.9716;
    double longitude = 77.5946;
    double altitude = 50.0;      // meters
    double headingDeg = 0.0;     // 0 to 360
    double speedMps = 0.0;       // m/s
    int batteryPercent = 100;    // 0 to 100
    GpsFix gpsFix = GpsFix::Fix3D;
};
