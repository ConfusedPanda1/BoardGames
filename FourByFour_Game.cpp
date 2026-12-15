#include "FourByFour_Game.h"
#include <iostream>

#include <cstdlib>


FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int fromX = *move.get_from_x();
    int fromY = *move.get_from_y();
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(fromX, fromY) || !in_bounds(x, y)) return false;
    if (board[fromX][fromY] != s || board[x][y] != BLANK) return false;
    if (std::abs(x - fromX) + std::abs(y - fromY) != 1) return false;

    board[fromX][fromY] = BLANK;
    board[x][y] = s;
    n_moves++;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) return true;
            if (board[j][i] == s && board[j + 1][i] == s && board[j + 2][i] == s) return true;
        }
    }
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
                return true;
            if (board[i][j + 2] == s && board[i + 1][j + 1] == s && board[i + 2][j] == s) return true;
        }
    }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    return !is_win(player) && (n_moves >= 100 || get_valid_moves(other).empty());
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board[i][j] != symbol)
                continue;

            for (int d = 0; d < 4; d++) {
                int x = i + dx[d];
                int y = j + dy[d];
                if (in_bounds(x, y) && board[x][y] == BLANK)
                    moves.push_back(bgf::Move<char>(x, y, symbol, i, j));
            }
        }
    }
    return moves;
}


std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(std::string("Player ") + symbols[i]);

        int choice;
        std::cout << "1. Human\n2. Random Computer\n> ";
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Enter 1 or 2: ";
        }

        if (choice == 1)
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        else
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
    }
    return players;
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fromX, fromY, x, y;
    std::cout << player.get_name()<< '(' << player.get_symbol() << " )  enter from (row col) to (row col): ";

    if (!(std::cin >> fromX >> fromY >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol(), fromX, fromY);
}
