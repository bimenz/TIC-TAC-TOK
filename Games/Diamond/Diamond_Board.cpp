#include <iostream>
#include <iomanip>
#include <cctype>  // for toupper()
#include "Diamond_Board.h"

using namespace std;

bool IsValidCell(int x, int y){
    return (abs(x - 3) + abs(y - 3) <= 3);
}

Diamond_Board::Diamond_Board() : Board(7, 7) {
    // Initialize all cells with blank_symbol
    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            if(IsValidCell(i,j))board[i][j]=blank_symbol;
            else board[i][j]='#';
        }
    }
}

bool Diamond_Board::update_board(Move<char>* move) {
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
            lst_move={x,y};
            board[x][y] = toupper(mark);
        }
        return true;
    }
    return false;
}

bool Diamond_Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();
    auto [x, y] = lst_move;
    
    int dx[4] = {0, 1, 1, 1};
    int dy[4] = {1, 0, 1, -1};
    
    int line_lengths[4] = {1, 1, 1, 1};
    
    for (int i = 0; i < 4; i++) {
        for (int sign : {-1, 1}) {
            int cx = x + sign * dx[i];
            int cy = y + sign * dy[i];
            
            while (IsValidCell(cx, cy) && board[cx][cy] == sym) {
                line_lengths[i]++;
                cx += sign * dx[i];
                cy += sign * dy[i];
            }
        }
    }
    // if lst move made a new line check around that line for other lines to check if the player won
    vector<int> valid_dirs;
    for (int i = 0; i < 4; i++) {
        if (line_lengths[i] >= 3) {
            valid_dirs.push_back(i);
        }
    }
    
    if (valid_dirs.empty()) return false;
    
    
    for (int dir : valid_dirs) {
        vector<pair<int, int>> cells_in_line;
        cells_in_line.push_back({x, y});
        
        // Get all cells in this line
        for (int sign : {-1, 1}) {
            int cx = x + sign * dx[dir];
            int cy = y + sign * dy[dir];
            
            while (IsValidCell(cx, cy) && board[cx][cy] == sym) {
                cells_in_line.push_back({cx, cy});
                cx += sign * dx[dir];
                cy += sign * dy[dir];
            }
        }
        
        int current_line_length = cells_in_line.size();
        
        for (auto [cell_x, cell_y] : cells_in_line) {
            for (int other_dir = 0; other_dir < 4; other_dir++) {
                if (other_dir == dir) continue;
                
                int other_length = 1;
                for (int sign : {-1, 1}) {
                    int cx = cell_x + sign * dx[other_dir];
                    int cy = cell_y + sign * dy[other_dir];
                    
                    while (IsValidCell(cx, cy) && board[cx][cy] == sym) {
                        other_length++;
                        cx += sign * dx[other_dir];
                        cy += sign * dy[other_dir];
                    }
                }
                
                if ((current_line_length >= 3 && other_length >= 4) ||
                    (current_line_length >= 4 && other_length >= 3)) {
                    return true;
                }
            }
        }
    }
    
    return false;
}

bool Diamond_Board::is_draw(Player<char>* player) {
    return (n_moves == 25 && !is_win(player));
}

bool Diamond_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}