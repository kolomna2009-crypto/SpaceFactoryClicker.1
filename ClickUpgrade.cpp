#include "ClickUpgrade.h"

ClickUpgrade::ClickUpgrade(const std::string& name, const std::string& desc,
    double cost, double power)
    : Upgrade(name, desc, cost), powerPerLevel(power) {
}

void ClickUpgrade::applyEffect(double& clickPower, double& resourcesPerSec) {
    clickPower += powerPerLevel * level;
}