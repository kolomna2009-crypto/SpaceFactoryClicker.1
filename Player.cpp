#include "Player.h"
#include "Shop.h"
#include <iostream>

Player::Player() : resources(0), clickPower(1.0), resourcesPerSecond(0), shop(nullptr) {}

Player::~Player() {
    // Shop удаляется в Game
}

void Player::click() {
    resources += clickPower;
    std::cout << "⚡ Click! +" << clickPower << " resources\n";
}

void Player::update() {
    if (resourcesPerSecond > 0) {
        resources += resourcesPerSecond;
    }
}

void Player::displayStatus() const {
    std::cout << "\n=== FACTORY STATUS ===\n";
    std::cout << "📦 Resources: " << resources << "\n";
    std::cout << "⚡ Click power: " << clickPower << "\n";
    std::cout << "🔄 Auto-generation: " << resourcesPerSecond << "/sec\n";
    if (shop) {
        std::cout << "🛒 Upgrades available: " << shop->getUpgradeCount() << "\n";
    }
}

void Player::setShop(Shop* shopPtr) {
    shop = shopPtr;
}

void Player::openShop() {
    if (!shop) {
        std::cout << "Shop not available!\n";
        return;
    }

    bool inShop = true;
    while (inShop) {
        shop->displayShop(resources);

        std::cout << "\nChoose upgrade (1-" << shop->getUpgradeCount() << ") or 0 to exit: ";
        int choice;
        std::cin >> choice;

        if (choice == 0) {
            inShop = false;
        }
        else if (choice >= 1 && choice <= shop->getUpgradeCount()) {
            if (shop->buyUpgrade(choice, resources)) {
                // Пересчитываем эффекты после покупки
                clickPower = 1.0;
                resourcesPerSecond = 0.0;
                shop->applyAllUpgrades(clickPower, resourcesPerSecond);
            }
        }
        else {
            std::cout << "Invalid choice!\n";
        }
    }
}

double Player::getResources() const { return resources; }
double Player::getClickPower() const { return clickPower; }
double Player::getResourcesPerSecond() const { return resourcesPerSecond; }
void Player::addResources(double amount) { resources += amount; }