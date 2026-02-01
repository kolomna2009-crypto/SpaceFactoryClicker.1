#pragma once
#include "Upgrade.h"

class AutoGenerator : public Upgrade {
private:
    double resourcesPerSecPerLevel;

public:
    AutoGenerator(const std::string& name, const std::string& desc,
        double cost, double rps);
    void applyEffect(double& clickPower, double& resourcesPerSec) override;
};