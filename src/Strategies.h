#pragma once
#include "Simulator.h"
#include <random>

class HoverStrategy : public MovementStrategy {
public:
    void step(Telemetry& t, bool failure) override;
private:
    std::mt19937 rng_{std::random_device{}()};
};

class RandomWalkStrategy : public MovementStrategy {
public:
    void step(Telemetry& t, bool failure) override;
private:
    std::mt19937 rng_{std::random_device{}()};
    double clamp(double v, double lo, double hi);
};
