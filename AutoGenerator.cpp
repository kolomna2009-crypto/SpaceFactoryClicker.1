#include "AutoGenerator.h"

AutoGenerator::AutoGenerator(const std::string& name, const std::string& desc,
    double cost, double rps)
    : Upgrade(name, desc, cost), resourcesPerSecPerLevel(rps) {
}

void AutoGenerator::applyEffect(double& clickPower, double& resourcesPerSec) {
    resourcesPerSec += resourcesPerSecPerLevel * level;
}