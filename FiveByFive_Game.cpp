#include "FiveByFive_Game.h"
#include <iostream>
#include <limits>
// ================== FiveByFiveBoard ==================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

int FiveByFiveBoard::count_sequences(char symbol) const {
    int count = 0;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                ++count;
            }
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol) {
                ++count;
            }
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                ++count;
            }
            if (board[i][j + 2] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j] == symbol) {
                ++count;
            }
        }
    }
    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    if (n_moves >= 24) {
        return false;
    }

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return count_sequences(sym) > count_sequences(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return count_sequences(sym) < count_sequences(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) {
        return false;
    }

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';
    return count_sequences(sym) == count_sequences(opp);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) {
        return moves;
    }

    moves.reserve(24 - n_moves);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ================== FiveByFiveConsoleUI ==================

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType FiveByFiveConsoleUI::prompt_player_type(const std::string& label) {
    int choice;
    while (true) {
        std::cout << "Choose " << label << " type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random\n";
        std::cout << "Enter choice (1 or 2): ";

        if (std::cin >> choice) {
            if (choice == 1) return bgf::PlayerType::HUMAN;
            if (choice == 2) return bgf::PlayerType::RANDOM;
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cout << "Invalid choice. Please enter 1 or 2.\n";
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}