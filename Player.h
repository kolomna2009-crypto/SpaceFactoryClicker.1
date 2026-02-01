#pragma once
#include <string>

class Shop;  // Предварительное объявление

class Player {
private:
    std::string name;
    double resources;
    double clickPower;
    double resourcesPerSecond;
    Shop* shop;

public:
    Player();
    ~Player();

    void click();
    void update(); // Для авто-генерации
    void displayStatus() const;

    // Магазин
    void setShop(Shop* shopPtr);
    void openShop();

    // Геттеры
    double getResources() const;
    double getClickPower() const;
    double getResourcesPerSecond() const;

    // Сеттеры
    void addResources(double amount);
};