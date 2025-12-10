#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Ultimate_Board.h"

using namespace std;

Ultimate_Board::Ultimate_Board() : Board(9, 9)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

bool Ultimate_Board::update_board(Move<char> *move)
{
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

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
            last_move = {x, y};

            if (mega_board[x % 3][y % 3] == blank_symbol)
            {
                for (int i = 0; i < rows; i++)
                {
                    for (int j = 0; j < columns; j++)
                    {
                        if (i >= x % 3 * 3 && i <= x % 3 * 3 + 2 && j >= y % 3 * 3 && j <= y % 3 * 3 + 2)
                        {
                            if (board[i][j] == can_not_play_symbol)
                            {
                                board[i][j] = blank_symbol;
                            }
                        }
                        else
                        {
                            if (board[i][j] == blank_symbol)
                            {
                                board[i][j] = can_not_play_symbol;
                            }
                        }
                    }
                }
            }
            else
            {
                for (int i = 0; i < rows; i++)
                {
                    for (int j = 0; j < columns; j++)
                    {
                        if (mega_board[i / 3][j / 3] == blank_symbol)
                        {
                            if (board[i][j] == can_not_play_symbol)
                            {
                                board[i][j] = blank_symbol;
                            }
                        }
                        else
                        {
                            if (board[i][j] == blank_symbol)
                            {
                                board[i][j] = can_not_play_symbol;
                            }
                        }
                    }
                }
            }
        }
        return true;
    }
    return false;
}

bool Ultimate_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();

    // A function to check for the three consecutive symbol
    auto all_equal = [&](char a, char b, char c)
    {
        return a == b && b == c && a != blank_symbol;
    };

    // Get the position of the top left corner of the small board where the last move made
    pair<int, int> small_board_top_left_pos = {(last_move.first / 3) * 3, (last_move.second / 3) * 3};
    auto [r, c] = small_board_top_left_pos;

    // ===================== Check small board start =====================

    // Check rows and columns of the small board where the player made his move on (3 x 3)
    for (int i = 0; i < 3; i++)
    {
        if ((all_equal(board[r + i][c + 0], board[r + i][c + 1], board[r + i][c + 2]) && board[r + i][c + 0] == sym) ||
            (all_equal(board[r + 0][c + i], board[r + 1][c + i], board[r + 2][c + i]) && board[r + 0][c + i] == sym))
        {
            mega_board[r / 3][c / 3] = sym;
        }
    }

    // Check diagonals of the small board where the player made his move on (3 x 3)
    if ((all_equal(board[r + 0][c + 0], board[r + 1][c + 1], board[r + 2][c + 2]) && board[r + 1][c + 1] == sym) ||
        (all_equal(board[r + 0][c + 2], board[r + 1][c + 1], board[r + 2][c + 0]) && board[r + 1][c + 1] == sym))
    {
        mega_board[r / 3][c / 3] = sym;
    }

    // ===================== Check small board end =====================

    // ===================== Check mega board start =====================

    // Check rows and columns of the mega board (9 x 9)
    for (int i = 0; i < 3; i++)
    {
        if ((all_equal(mega_board[i][0], mega_board[i][1], mega_board[i][2]) && mega_board[i][0] == sym) ||
            (all_equal(mega_board[0][i], mega_board[1][i], mega_board[2][i]) && mega_board[0][i] == sym))
            return true;
    }

    // Check diagonals of the mega board (9 x 9)
    if ((all_equal(mega_board[0][0], mega_board[1][1], mega_board[2][2]) && mega_board[1][1] == sym) ||
        (all_equal(mega_board[0][2], mega_board[1][1], mega_board[2][0]) && mega_board[1][1] == sym))
        return true;

    // ===================== Check mega board end =====================

    return false;
}

bool Ultimate_Board::is_draw(Player<char> *player)
{
    return (n_moves == 81 && !is_win(player));
}

bool Ultimate_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}