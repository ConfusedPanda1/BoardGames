#include "WordBoard_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

WordBoard::WordBoard(): bgf::Board<char>(3, 3, BLANK) {
    load_words();
}

void WordBoard::load_words() {
    std::ifstream file("dic.txt");
    if(!file.is_open()){
        std::cerr<<"Could not open dic.txt\n";
        return;
    }
    std::string w;
    while (file >> w) {
        words.push_back(w);
    }
}

bool WordBoard::word_exist(const std::string& w) const {
    for (const std::string& x : words) {
        if (x == w) {
            return true;
        }
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = std::toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(letter)) {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    
    for (int i = 0; i < 3; ++i) {
        std::string row = { board[i][0], board[i][1], board[i][2] };
        std:: string RowRev = {board[i][2] , board[i][1] ,board[i][0]};
        if (word_exist(row) || word_exist(RowRev)) return true;
    }

    for (int j = 0; j < 3; ++j) {
        std::string col = { board[0][j], board[1][j], board[2][j] };
        std:: string ColRev = {board[2][j] , board[1][j] ,board[0][j]};

        if (word_exist(col)||word_exist(ColRev)) return true;
    }

    std::string d1 = { board[0][0], board[1][1], board[2][2] };
    std::string d1Rev = { board[2][2], board[1][1], board[0][0] };
    std::string d2 = { board[0][2], board[1][1], board[2][0] };
    std::string d2Rev = { board[2][0], board[1][1], board[0][2] };
    if (word_exist(d1) || word_exist(d2) || word_exist(d1Rev) || word_exist(d2Rev)) {
        return true;
    }

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return !is_win(player) && n_moves >= 9;
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                for(char c = 'A' ; c <= 'Z' ; c++)
                moves.emplace_back(i, j, c);
            }
        }
    }
    return moves;
}

// ==================== WordConsoleUI ====================
WordConsoleUI::WordConsoleUI(): bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType WordConsoleUI::prompt_player_type(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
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
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter x and y (0 to 2) and letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x and y (0 to 2) and a letter: ";
    }

    return bgf::Move<char>(x, y, std::toupper(letter));
}