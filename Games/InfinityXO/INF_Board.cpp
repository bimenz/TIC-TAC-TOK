#include <iostream>
#include <iomanip>
#include <cctype>  // for toupper()
#include "INF_Board.h"

using namespace std;

INF_Board::INF_Board() : Board(3, 3) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool INF_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    

    // Validate move and apply if valid
    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
    (board[x][y] == blank_symbol || mark == 0)) {
        
        if (mark == 0) { // Undo move
            n_moves--;
            board[x][y] = blank_symbol;
        }
        else {         // Apply move
            n_moves++;
            board[x][y] = toupper(mark);
        }
        //code for infinity 
        q.push({x,y});
        count=(count+1)%3;
        if(!q.empty()&&count%3==0){
            auto [a,b]=q.front();
            q.pop();
            n_moves--;
            board[a][b] = blank_symbol;
        }
        return true;
    }
    return false;
}

bool INF_Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();

    auto all_equal = [&](char a, char b, char c) {
        return a == b && b == c && a != blank_symbol;
        };

    // Check rows and columns
    for (int i = 0; i < rows; ++i) {
        if ((all_equal(board[i][0], board[i][1], board[i][2]) && board[i][0] == sym) ||
            (all_equal(board[0][i], board[1][i], board[2][i]) && board[0][i] == sym))
            return true;
    }

    // Check diagonals
    if ((all_equal(board[0][0], board[1][1], board[2][2]) && board[1][1] == sym) ||
        (all_equal(board[0][2], board[1][1], board[2][0]) && board[1][1] == sym))
        return true;

    return false;
}

bool INF_Board::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_win(player));
}

bool INF_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}