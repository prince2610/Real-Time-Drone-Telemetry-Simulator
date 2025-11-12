#pragma once
#include "Telemetry.h"

class MovementStrategy {
public:
    virtual ~MovementStrategy() = default;
    // Perform one step; 'failure' flag applies failure behavior (gps drop, fast battery drain)
    virtual void step(Telemetry& t, bool failure) = 0;
};
