#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "SUS_Board.h"

using namespace std;

SUS_Board::SUS_Board() : Board(3, 3)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

bool SUS_Board::update_board(Move<char> *move)
{
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    // Validate move and apply if valid
    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (board[x][y] == blank_symbol || mark == 0))
    {

        if (mark == 0)
        { // Undo move
            n_moves--;
            board[x][y] = blank_symbol;
        }
        else
        { // Apply move
            n_moves++;
            board[x][y] = toupper(mark);
        }
        return true;
    }
    return false;
}

void SUS_Board::count_sus(Player<char> *player)
{
    // Get the symbol of the player to update its sus count
    const char sym = player->get_symbol();

    // A function that checks if sus word is made
    auto sus_made = [&](char a, char b, char c)
    {
        return a == 'S' && b == 'U' && c == 'S';
    };

    int total_sus_count = 0;

    // Count sus in rows and columns
    for (int i = 0; i < rows; ++i)
    {
        if ((sus_made(board[i][0], board[i][1], board[i][2])))
            total_sus_count++;

        if ((sus_made(board[0][i], board[1][i], board[2][i])))
            total_sus_count++;
    }

    // Count sus in diagonals
    if ((sus_made(board[0][0], board[1][1], board[2][2])))
        total_sus_count++;

    if ((sus_made(board[0][2], board[1][1], board[2][0])))
        total_sus_count++;

    // Update the player with the new made sus
    pl_sus_count[sym] += total_sus_count - current_sus_count;

    // Update the current sus count with the total sus count
    current_sus_count = total_sus_count;
}

bool SUS_Board::is_win(Player<char> *player)
{
    // Update the count after each move
    count_sus(player);

    // Check the win condition when the grid is full
    if (n_moves == 9 && 2 * pl_sus_count[player->get_symbol()] > current_sus_count)
        return true;

    return false;
}

bool SUS_Board::is_lose(Player<char> *player)
{
    // Check the win condition when the grid is full
    if (n_moves == 9 && 2 * pl_sus_count[player->get_symbol()] < current_sus_count)
        return true;

    return false;
}

bool SUS_Board::is_draw(Player<char> *player)
{
    return (n_moves == 9 && !is_win(player));
}

bool SUS_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}