#pragma once
#include "Upgrade.h"

class ClickUpgrade : public Upgrade {
private:
    double powerPerLevel;

public:
    ClickUpgrade(const std::string& name, const std::string& desc,
        double cost, double power);
    void applyEffect(double& clickPower, double& resourcesPerSec) override;
};