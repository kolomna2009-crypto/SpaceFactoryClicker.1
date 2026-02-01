#include "Shop.h"
#include "ClickUpgrade.h"
#include "AutoGenerator.h"
#include <iostream>

Shop::Shop() {
    initializeUpgrades();
}

Shop::~Shop() {
    for (auto upgrade : availableUpgrades) {
        delete upgrade;
    }
}

void Shop::initializeUpgrades() {
    // Клик-улучшения
    availableUpgrades.push_back(new ClickUpgrade(
        "Laser Cutter", "Increase click power", 10, 1.0));
    availableUpgrades.push_back(new ClickUpgrade(
        "Plasma Torch", "Powerful energy beam", 100, 5.0));
    availableUpgrades.push_back(new ClickUpgrade(
        "Quantum Drill", "Extreme mining power", 1000, 25.0));

    // Авто-генераторы
    availableUpgrades.push_back(new AutoGenerator(
        "Mining Robot", "Automatically collects resources", 50, 0.1));
    availableUpgrades.push_back(new AutoGenerator(
        "Resource Pump", "Sucks resources from space", 500, 1.0));
    availableUpgrades.push_back(new AutoGenerator(
        "Black Hole Generator", "Consumes asteroids", 5000, 10.0));
}

void Shop::displayShop(double playerResources) const {
    std::cout << "\n=== UPGRADE SHOP ===\n";
    std::cout << "Your resources: " << playerResources << "\n\n";

    for (size_t i = 0; i < availableUpgrades.size(); i++) {
        std::cout << "[" << i + 1 << "] ";
        availableUpgrades[i]->displayInfo();

        // Показываем, можно ли купить
        if (availableUpgrades[i]->canBuy(playerResources)) {
            std::cout << "  [CAN BUY]\n";
        }
        else {
            std::cout << "  [Need: " << availableUpgrades[i]->getNextCost() - playerResources << " more]\n";
        }
        std::cout << "\n";
    }
    std::cout << "[0] - Back to main menu\n";
}

bool Shop::buyUpgrade(int index, double& playerResources) {
    if (index < 1 || index > static_cast<int>(availableUpgrades.size())) {
        return false;
    }

    Upgrade* upgrade = availableUpgrades[index - 1];
    if (upgrade->buy(playerResources)) {
        std::cout << "✅ Purchased: " << upgrade->getName() << " (Level " << upgrade->getLevel() << ")\n";
        return true;
    }
    else {
        std::cout << "❌ Not enough resources!\n";
        return false;
    }
}

void Shop::applyAllUpgrades(double& clickPower, double& resourcesPerSec) {
    for (auto upgrade : availableUpgrades) {
        upgrade->applyEffect(clickPower, resourcesPerSec);
    }
}

int Shop::getUpgradeCount() const {
    return static_cast<int>(availableUpgrades.size());
}