#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>


SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int currentScore = 0 ;
    int newScore = 0;
    char sym = move.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
            currentScore++;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
            currentScore++;
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
        currentScore++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
        currentScore++;

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S')
            newScore++;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S')
            newScore++;
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S')
        newScore++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S')
        newScore++;
    if (newScore > currentScore) {
        if (sym == 'S')
            SplayerMoves += newScore-currentScore;
        else
            UplayerMoves += newScore-currentScore;
    }


    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves == 9)
        return SplayerMoves>UplayerMoves;
    return false;
}
bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves == 9)
        return UplayerMoves>SplayerMoves;
    return false;

}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 9 && getSplayer()==getUplayer())
        return true;
    else
        return false;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


SUSConsole::SUSConsole()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsole::setup_players() {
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
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}