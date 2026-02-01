#include "Game.h"
#include <iostream>
#include <cctype>
#include <conio.h>  // Для _kbhit()
#include <chrono>

Game::Game() : isRunning(true) {
    player.setShop(&shop);
    std::cout << " Space Factory initialized!\n";
}

void Game::run() {
    std::cout << "=== SPACE FACTORY CLICKER ===\n\n";

    auto lastUpdate = std::chrono::steady_clock::now();

    while (isRunning) {
        // Авто-генерация каждую секунду
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - lastUpdate);

        if (elapsed.count() >= 1) {
            player.update();
            lastUpdate = now;
        }

        displayMenu();

        // Ждем ввода пользователя
        char choice = waitForInput();
        processInput(choice);

        // Проверка на победу
        if (player.getResources() >= 10000) {
            std::cout << "\n CONGRATULATIONS! You've collected 10,000 resources!\n";
            std::cout << "You win the game!\n";
            isRunning = false;
        }
    }
}

char Game::waitForInput() {
    // Ждем, пока пользователь нажмет клавишу
    while (!_kbhit()) {
        // Можно добавить небольшую задержку, чтобы не нагружать процессор
        // Но в данном случае просто ждем
    }
    return _getch();  // Получаем символ без Enter
}

void Game::displayMenu() const {
    std::cout << "\n=== MAIN MENU ===\n";
    std::cout << "[C] - Click (mine resources)\n";
    std::cout << "[S] - Shop (buy upgrades)\n";
    std::cout << "[I] - Info (factory status)\n";
    std::cout << "[A] - Auto-status (resources per second)\n";
    std::cout << "[Q] - Quit game\n";
    std::cout << "Choice: ";
}

void Game::processInput(char choice) {
    // Убрали проверку _kbhit(), так как теперь мы гарантированно имеем ввод

    switch (toupper(choice)) {
    case 'C':
        player.click();
        break;
    case 'S':
        player.openShop();
        break;
    case 'I':
        player.displayStatus();
        break;
    case 'A': {
        double rps = player.getResourcesPerSecond();
        if (rps > 0) {
            std::cout << "\n Auto-generating: " << rps << " resources/sec\n";
        }
        else {
            std::cout << "\n No auto-generation. Buy upgrades in shop!\n";
        }
        // Добавим ожидание, чтобы пользователь увидел сообщение
        std::cout << "Press any key to continue...";
        _getch();
        break;
    }
    case 'Q':
        isRunning = false;
        std::cout << "\n Thanks for playing!\n";
        player.displayStatus();
        break;
    default:
        std::cout << "Unknown command! Try C, S, I, A or Q.\n";
        // Добавим ожидание, чтобы пользователь увидел сообщение об ошибке
        std::cout << "Press any key to continue...";
        _getch();
    }
}

void Game::updateGame()
{
}