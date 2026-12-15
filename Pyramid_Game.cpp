#include "Pyramid_Game.h"
#include <iostream>

#include <cstdlib>



PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK)
{
    board[0] = { '#', '#', BLANK, '#', '#' };
    board[1] = { '#', BLANK , BLANK, BLANK, '#' };
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int j = 0; j < 3; j++) {
        if (board[2][j] == s && board[2][j + 1] == s && board[2][j + 2] == s) return true;
    }
    return (board[1][1] == s && board[1][2] == s && board[1][3] == s) || (board[0][2] == s && board[1][2] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s) || (board[0][2] == s && board[1][3] == s && board[2][4] == s);
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == BLANK)
                moves.push_back(bgf::Move<char>(i, j, symbol));
        }
    }
    return moves;
}


void PyramidConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n  0   1   2   3   4\n";
    for (int i = 0; i < 3; i++) {
        std::cout << i << " ";
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == '#')
                std::cout << "    ";
            else
                std::cout << "[" << matrix[i][j] << "] ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++)
        {
        std::string name = prompt_player_name(std::string("Player ") + symbols[i]);

        int choice;
        std::cout << "1. Human\n"
                     "2. Random Computer\n> ";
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

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << player.get_symbol() << " enter row and column: ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
