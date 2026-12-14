#include "Numerical_Game.h"
#include <iostream>
#include <limits>
using namespace std;

NumericalBoard::NumericalBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool NumericalBoard::is_used(char sym) const {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == sym) {
                return true;
            }
        }
    }
    return false;
}

bool NumericalBoard::valid_turn(char sym) const {
    if (sym < '1' || sym > '9' || is_used(sym)) {
        return false;
    }

    int num = sym - '0';
    if (n_moves % 2 == 0) {
        return (num % 2 == 1);
    }
    return (num % 2 == 0);
}

bool NumericalBoard::sum_is_15(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) {
        return false;
    }
    return ((a - '0') + (b - '0') + (c - '0')) == 15;
}

bool NumericalBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || !valid_turn(sym)) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;

    for (int i = 0; i < 3; ++i) {
        if (sum_is_15(board[i][0], board[i][1], board[i][2]) ||
            sum_is_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return sum_is_15(board[0][0], board[1][1], board[2][2]) ||
           sum_is_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9) && !is_win(player);
}

unique_ptr<bgf::Board<char>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}

vector<bgf::Move<char>> NumericalBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] != BLANK) {
                continue;
            }
            for (char ch = '1'; ch <= '9'; ++ch) {
                int num = ch - '0';
               if (symbol == '1' && num % 2 == 1 && !is_used(ch)) {
                    moves.push_back(bgf::Move<char>(i, j, ch));
                }
                else if (symbol == '2' && num % 2 == 0 && !is_used(ch)) {
                    moves.push_back(bgf::Move<char>(i, j, ch));
                }
            }
        }
    }

    return moves;
}

NumericalConsoleUI::NumericalConsoleUI()
:bgf::ConsoleUI<char>(3){
}

bgf::PlayerType NumericalConsoleUI::prompt_player_type(const std:: string& label ) {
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

std::array<std::shared_ptr<bgf::Player<char>> ,2>  NumericalConsoleUI::setup_players(){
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
    return{
        create_player("Player 1" , '1'),
        create_player("Player 2" , '2')
    };
}

std::optional<bgf::Move<char>> NumericalConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y, number;
    bool odd_turn = (player.get_symbol() == '1');

    while (true) {
        cout << "\n" << player.get_name() << ", enter row, column and number (row 0-2, column 0-2, "
             << (odd_turn ? "odd number: 1 3 5 7 9" : "even number: 2 4 6 8") << "): ";

        if (!(cin >> x >> y >> number)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter three numbers.\n";
            continue;
        }
        if (x < 0 || x > 2 || y < 0 || y > 2) {
            cout << "Coordinates must be between 0 and 2.\n";
            continue;
        }
        if (number < 1 || number > 9) {
            cout << "Number must be between 1 and 9.\n";
            continue;
        }
        if ((number % 2 == 1) != odd_turn) {
            cout << (odd_turn ? "You must use an odd number.\n" : "You must use an even number.\n");
            continue;
        }

        const bgf::Board<char>* b = player.get_board_ptr();
        bool used = false;
        if (b) {
            for (const auto& row : b->get_board_matrix())
                for (char c : row)
                    if (c == char('0' + number)) used = true;
        }
        if (used) {
            cout << "This number was already used.\n";
            continue;
        }

        return bgf::Move<char>(x, y, char('0' + number));
    }
}