#pragma once
#include "Player.h"
#include "Shop.h"

class Game {
private:
    Player player;
    Shop shop;
    bool isRunning;

    void displayMenu() const;
    void processInput(char choice);
    void updateGame();
    char waitForInput();

public:
    Game();
    void run();
};