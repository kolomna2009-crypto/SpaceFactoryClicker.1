#pragma once
#include <vector>
#include "Upgrade.h"

class Shop {
private:
    std::vector<Upgrade*> availableUpgrades;

public:
    Shop();
    ~Shop();

    void initializeUpgrades();
    void displayShop(double playerResources) const;
    bool buyUpgrade(int index, double& playerResources);
    void applyAllUpgrades(double& clickPower, double& resourcesPerSec);

    int getUpgradeCount() const;
};