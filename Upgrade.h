#pragma once
#include <string>
#include <iostream>

class Upgrade {
protected:
    std::string name;
    std::string description;
    double baseCost;
    int level;
    double costMultiplier;

public:
    Upgrade(const std::string& name, const std::string& desc, double cost);
    virtual ~Upgrade() = default;

    virtual bool canBuy(double resources) const;
    virtual bool buy(double& resources); // возвращает true если куплено
    virtual void applyEffect(double& clickPower, double& resourcesPerSec) = 0;
    virtual void displayInfo() const;

    // Геттеры
    std::string getName() const;
    double getCost() const;
    int getLevel() const;
    double getNextCost() const;
};