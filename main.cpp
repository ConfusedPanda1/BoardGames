#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "infinte_XO.h"
#include <iostream>

void play_infinite_xo() {
    auto ui = std::make_shared<infiniteXOConsoleUI>();
    auto board = std::make_shared<infiniteXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_memory_xo() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game( board , players , ui);
    game.run();
}

int main() {
    while (true) {
        std::cout
            << "    Welcome to our BoardGames \n"
            << "1. Memory X-O (3x3)\n"
            << "2. Infinite X-O (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_memory_xo();
                break;
            case 2:
                play_infinite_xo();
                break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}