#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "infinte_XO.h"
#include "SUS.h"
#include "Numerical_Game.h"
#include "WordBoard_Game.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "FiveByFive_Game.h"
#include "Fourinarow.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include <iostream>

void play_infinite_xo() {
    auto ui = std::make_shared<infiniteXOConsoleUI>();
    auto board = std::make_shared<infiniteXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_SUS() {
    auto ui = std::make_shared<SUSConsole>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Fourinarow() {
    auto ui = std::make_shared<FourinarowConsole>();
    auto board = std::make_shared<FourinarowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_FiveByFive() {
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Diamond_Game() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_WordBoard() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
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


void play_4x4() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}



int main() {
    while (true) {
        std::cout
            << "Welcome to our BoardGames \n"
            << "1. Memory Tic-Tac-Toe (3x3)\n"
            << "2. Infinite Tic-Tac-Toe (3x3)\n"
            << "3. SUS\n"
            << "4. Misere Tic-Tac-Toe\n"
            << "5. Diamond Tic-Tac-Toe\n"
            << "6. Numerical Tic-Tac-Toe\n"
            << "7. FiveByFive Tic-Tac-Toe\n"
            << "8. Word Tic-Tac-Toe\n"
            << "9. FourInaRow\n"
            << "10. FourByFour Tic-Tac-Toe\n"
            << "11. Pyramid Tic-Tac-Toe\n"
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
            case 3:
                play_SUS();
                break;
            case 4:
                play_Misere();
                break;
            case 5:
                play_Diamond_Game();
                break;
            case 6:
                play_Numerical();
                break;
            case 7:
                play_FiveByFive();
                break;
            case 8:
                play_WordBoard();
                break;
            case 9:
                play_Fourinarow();
                break;
            case 10:
                play_4x4();
                break;
            case 11:
                play_pyramid();
                break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}