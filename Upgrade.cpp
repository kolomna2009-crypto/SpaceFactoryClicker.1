#include "Upgrade.h"
#include <cmath>

Upgrade::Upgrade(const std::string& name, const std::string& desc, double cost)
    : name(name), description(desc), baseCost(cost), level(0), costMultiplier(1.15) {
}

bool Upgrade::canBuy(double resources) const {
    return resources >= getNextCost();
}

bool Upgrade::buy(double& resources) {
    double nextCost = getNextCost();
    if (resources >= nextCost) {
        resources -= nextCost;
        level++;
        return true;
    }
    return false;
}

void Upgrade::displayInfo() const {
    std::cout << "[" << name << "] Lvl " << level << "\n";
    std::cout << "  " << description << "\n";
    std::cout << "  Cost: " << getNextCost() << " resources\n";
    std::cout << "  Your level: " << level << "\n";
}

std::string Upgrade::getName() const { return name; }
double Upgrade::getCost() const { return baseCost; }
int Upgrade::getLevel() const { return level; }
double Upgrade::getNextCost() const {
    return baseCost * pow(costMultiplier, level);
}