#include"Diamond_Game.h"
#include<iostream>
#include<limits>
#include<cstdlib>

bool DiamondBoard::is_diamond_cell( int row , int col){
     return std::abs( row - CENTER ) + std::abs ( col - CENTER ) <= RADIUS;
}

DiamondBoard::DiamondBoard()
:bgf::Board<char>( SIZE , SIZE , BLANK){
}

bool DiamondBoard::update_board(const bgf::Move<char>&move){

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!is_diamond_cell(x ,y) || board[x][y]!=BLANK) return false;

    board[x][y] = symbol;
    n_moves++;
    return true;
}

bool DiamondBoard::has_line(char symbol , int length , int direction) const {

    static const int dx[] = {0 , 1 , 1 , 1};
    static const int dy[] = {1 , 0 , -1 , 1};

    for(int i = 0 ; i < rows ; i++ ){
        for(int j = 0 ; j < columns ; j++ ){
            int count = 0;

            while( count < length ){
                int x = i + count * dx[direction];
                int y = j + count * dy[direction];

                if( !in_bounds(x,y) || board[x][y] != symbol) break;

                count++;
            }
            if(count == length ) return true;
        }
    }
    return false;
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves( char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(TOTAL_CELLS - n_moves );

    for(int i = 0 ; i < rows ; i++ ){
        for( int j = 0 ; j < columns ; j++ ){
            if( is_diamond_cell(i,j) && board[i][j] == BLANK){
                moves.emplace_back(i,j,symbol);
            }
        }
    }
    return moves;
}

bool DiamondBoard::is_win( const bgf::Player<char>& player) const {
     char s = player.get_symbol();
     for( int d3 = 0 ; d3 < 4 ; d3++ ){
        if(!has_line( s, 3, d3)){
            continue;
        }
        for( int d4 = 0; d4 < 4; d4++ ){
            if(d4 != d3 && has_line(s,4,d4)) return true;
        }
     }
     return false;
}

bool DiamondBoard::is_draw( const bgf::Player<char>& player) const{
    return n_moves == TOTAL_CELLS && !is_win(player);
}

DiamondConsoleUI::DiamondConsoleUI()
 :bgf::ConsoleUI<char>(4){
 }
 bgf::PlayerType DiamondConsoleUI::prompt_player_type(const std::string& label){
    int choice;
    while(true){
        std::cout<< "choose " << label <<" type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random\n";
        std::cout << "Enter choice (1 or 2): ";
        
        if( std::cin>> choice){
            if(choice == 1) return bgf::PlayerType::HUMAN;
            if(choice == 2) return bgf::PlayerType::RANDOM;
        }
        else{
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cout<< " Invalid choice. Please enter 1 or 2 .\n";
    }
 }

 void DiamondConsoleUI::display_board_matrix( const std::vector<std::vector<char>>& matrix) const {
    const int last = DiamondBoard::SIZE - 1;

    std:: cout << "\n========== DIAMOND TIC TAC TOE ==========\n\n" <<"Coordinates: row, column (0 to " << last << ")\n\n";
    
    for(int i = 0; i <= last; i++) {
        for(int j = 0; j <= last; j++){
            if(!DiamondBoard::is_diamond_cell(i,j)) std::cout << "  .   ";

            else if (matrix[i][j] == ' ') std::cout <<"[" << i << "," << j << "] ";

            else {
                std::cout << "[ " << matrix[i][j] << " ] ";
            }
        }
        std::cout <<"\n";
    }
    std::cout << "\n=========================================\n";
 }

 std::array<std::shared_ptr<bgf::Player<char>>,2> DiamondConsoleUI :: setup_players(){
    auto create_player =[this](const std::string& label , char symbol) -> std::shared_ptr <bgf::Player<char>>{
     std::string name = prompt_player_name(label);
     bgf::PlayerType  type = prompt_player_type(label);
     switch(type){

        case bgf::PlayerType::RANDOM:

         return std:: make_shared<bgf::RandomPlayer<char>>(name,symbol);

         case bgf::PlayerType::HUMAN:

         default:

          return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
     }
    };
    return{
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
 }

 std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player){
    const int last = DiamondBoard::SIZE - 1;
    int x, y;
    while (true) {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter row and column (0 to " << last << "): ";

        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter two numbers.\n";
        }
        else if (x < 0  || x > last || y < 0 || y > last) {
            std::cout << "Coordinates must be between 0 and " << last << ".\n";
        }
        else if (!DiamondBoard::is_diamond_cell(x, y)) {
            std::cout << "This cell is outside the diamond. Try again.\n";
        }
        else {
            return bgf::Move<char>(x, y, player.get_symbol());
        }
    }
 }
