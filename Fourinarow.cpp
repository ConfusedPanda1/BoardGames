#include "Fourinarow.h"
#include <algorithm>
#include <iostream>
#include <limits>


FourinarowBoard::FourinarowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourinarowBoard::update_board(const bgf::Move<char>& move) {
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(0, y) || board[0][y] != BLANK) {
        return false;
    }
    for (int i = 5; i >= 0; i--) {
        if (board[i][y]== BLANK) {
            board[i][y] = sym;
            break;
        }
    }
    ++n_moves;
    return true;
}

bool FourinarowBoard::is_win(const bgf::Player<char>& player) const {
    int s = player.get_symbol();

    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == s && board[r][c+1] == s && board[r][c+2] == s && board[r][c+3] == s)
                return true;
        }
    }

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (board[r][c] == s && board[r+1][c] == s && board[r+2][c] == s && board[r+3][c] == s)
                return true;
        }
    }

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == s && board[r+1][c+1] == s && board[r+2][c+2] == s && board[r+3][c+3] == s)
                return true;
        }
    }

    for (int r = 3; r < 6; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == s && board[r-1][c+1] == s && board[r-2][c+2] == s && board[r-3][c+3] == s)
                return true;
        }
    }
    return false;
}
bool FourinarowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::vector<bgf::Move<char>> FourinarowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(42 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
FourinarowConsole::FourinarowConsole()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourinarowConsole::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"

            << "2. Random Computer\n";
        int choice = 1;
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }
        if (choice == 1)
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        else
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourinarowConsole::get_human_move(const bgf::Player<char>& player) {
    int y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter col (0 to 6): ";

    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(0, y, player.get_symbol());
}