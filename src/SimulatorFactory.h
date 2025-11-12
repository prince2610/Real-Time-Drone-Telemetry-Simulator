#pragma once
#include <memory>
#include <QString>
#include "Simulator.h"

class SimulatorFactory {
public:
    static std::unique_ptr<MovementStrategy> create(const QString& name);
};
