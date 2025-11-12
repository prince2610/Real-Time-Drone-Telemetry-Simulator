#include "Strategies.h"
#include <cmath>

static constexpr double kDtSec = 0.5; // 500 ms

static void applyFailure(Telemetry& t, bool failure) {
    if (failure) {
        t.gpsFix = GpsFix::NoFix;
        t.batteryPercent = std::max(0, t.batteryPercent - 5); // rapid faster
    } else {

        t.batteryPercent = std::max(0, t.batteryPercent - 1);
        if (t.gpsFix == GpsFix::NoFix) t.gpsFix = GpsFix::Fix2D; // recover slowly
        if (t.gpsFix == GpsFix::Fix2D && t.batteryPercent > 20) t.gpsFix = GpsFix::Fix3D;
    }
}

static void integratePosition(Telemetry& t) {
    // 1 deg lat ~ 111_320 m; 1 deg lon ~ 111_320 * cos(lat) m
    double meters = t.speedMps * kDtSec;
    double rad = t.headingDeg * M_PI / 180.0;
    double dx = meters * std::sin(rad); // east
    double dy = meters * std::cos(rad); // north

    double metersPerDegLat = 111320.0;
    double metersPerDegLon = metersPerDegLat * std::cos(t.latitude * M_PI / 180.0);

    t.latitude  += dy / metersPerDegLat;
    t.longitude += (metersPerDegLon != 0.0 ? dx / metersPerDegLon : 0.0);
}

void HoverStrategy::step(Telemetry& t, bool failure) {
    std::normal_distribution<double> drift(0.0, 0.05);
    t.headingDeg = std::fmod(std::max(0.0, t.headingDeg + drift(rng_)), 360.0);
    t.speedMps = std::max(0.0, t.speedMps + drift(rng_));
    t.speedMps = std::min(t.speedMps, 0.8);

    integratePosition(t);
    applyFailure(t, failure);
}

double RandomWalkStrategy::clamp(double v, double lo, double hi) {
    return std::max(lo, std::min(hi, v));
}

void RandomWalkStrategy::step(Telemetry& t, bool failure) {
    std::normal_distribution<double> dh(0.0, 10.0);
    std::normal_distribution<double> ds(0.0, 0.8);  // speed fluctuations
    std::normal_distribution<double> dz(0.0, 0.5);  // altitude variations

    t.headingDeg = std::fmod(t.headingDeg + dh(rng_) + 360.0, 360.0);
    t.speedMps = clamp(t.speedMps + ds(rng_), 0.0, 15.0);
    t.altitude = clamp(t.altitude + dz(rng_), 0.0, 120.0);

    integratePosition(t);
    applyFailure(t, failure);
}
