#include <iostream>
#include <iomanip>
#include <cctype>  // for toupper()
#include "ConnectFour_Board.h"

using namespace std;

ConnectFour_Board::ConnectFour_Board() : Board(6, 7) {
    // Initialize all cells with blank_symbol
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool ConnectFour_Board::update_board(Move<char>* move) {
    int y = move->get_y();
    char mark = move->get_symbol();
    int &x=Height[y];
    // Validate move and apply if valid
    if (!(y < 0 || y >= columns) && x<6) {
        board[5-x][y]=mark;
        lst_move={5-x,y};
        x++;
        n_moves++;
        return true;
    }
    return false;
}

bool ConnectFour_Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();
    auto [x,y]=lst_move;
    int cx,cy;
    int ConnectedCells[4]={1,1,1,1};
    for(int i=0;i<4;i++){
        for(auto sign:{-1,1}){
            cx=x+sign*dx[i],cy=y+sign*dy[i];
            for(int j=0;j<3;j++){
                if(cx<0 || cx>=6 || cy<0 || cy>=7 || board[cx][cy]!=sym)break;
                ConnectedCells[i]++;
                cx+=sign*dx[i],cy+=sign*dy[i];
            }
        }
    }
    for(int i=0;i<4;i++) if(ConnectedCells[i]>=4) return true;
    return false;
}

bool ConnectFour_Board::is_draw(Player<char>* player) {
    return (n_moves == 42 && !is_win(player));
}

bool ConnectFour_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}