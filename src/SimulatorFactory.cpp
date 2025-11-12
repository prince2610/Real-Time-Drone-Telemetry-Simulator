#include "SimulatorFactory.h"
#include "Strategies.h"

std::unique_ptr<MovementStrategy> SimulatorFactory::create(const QString& name) {
    if (name.compare("Hover", Qt::CaseInsensitive) == 0) {
        return std::make_unique<HoverStrategy>();
    }
    // default + "Random Walk"
    return std::make_unique<RandomWalkStrategy>();
}
