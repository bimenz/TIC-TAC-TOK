#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Obstacles_Board.h"

using namespace std;

Obstacles_Board::Obstacles_Board() : Board(6, 6)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

bool Obstacles_Board::update_board(Move<char> *move)
{
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();
    last_move = {x, y};

    // Validate move and apply if valid
    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (board[x][y] == blank_symbol || mark == 0))
    {
        if (mark == 0)
        {
            // Undo move
            n_moves--;
            board[x][y] = blank_symbol;
        }
        else
        {
            // Apply move
            n_moves++;
            board[x][y] = toupper(mark);

            // Add the two obstacles randomly as two moves
            if (toupper(mark) != 'O')
                return true;
            
            for (int i = 0; i < 2; i++)
            {
                while (true)
                {
                    int r = rand() % board.size();
                    int c = rand() % board[0].size();

                    if (!(r < 0 || r >= rows || c < 0 || c >= columns) && (board[r][c] == blank_symbol))
                    {
                        // Add the obstacles if the random selected cell is empty
                        n_moves++;
                        board[r][c] = '#';
                        break;
                    }
                }
            }
        }
        return true;
    }
    return false;
}

bool Obstacles_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();
    auto [x, y] = last_move;
    int cx, cy;
    int ConnectedCells[4] = {1, 1, 1, 1};

    for (int i = 0; i < 4; i++)
    {
        for (auto sign : {-1, 1})
        {
            cx = x + sign * dx[i], cy = y + sign * dy[i];

            for (int j = 0; j < 3; j++)
            {
                if (cx < 0 || cx >= board.size() || cy < 0 || cy >= board[0].size() || board[cx][cy] != sym)
                    break;

                ConnectedCells[i]++;
                cx += sign * dx[i], cy += sign * dy[i];
            }
        }
    }

    for (int i = 0; i < 4; i++)
    {
        if (ConnectedCells[i] >= 4)
            return true;
    }

    return false;
}

bool Obstacles_Board::is_draw(Player<char> *player)
{
    return (n_moves == 36 && !is_win(player));
}

bool Obstacles_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}
