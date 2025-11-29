#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "FiveByFive_Board.h"

using namespace std;

FiveByFive_Board::FiveByFive_Board() : Board(5, 5)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

bool FiveByFive_Board::update_board(Move<char> *move)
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

void FiveByFive_Board::count_connections()
{
    // Count the 3 symbol connections in each row
    for (int i = 0; i < 5; i++)
    {
        int seq = 0;
        char seq_char = 0;
        pair<char, int> three_seq_count = {0, 0};

        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == seq_char)
            {
                seq++;
            }
            else
            {
                seq_char = board[i][j];
                seq = 1;
            }

            if (seq >= 3)
            {
                three_seq_count.first = seq_char;
                three_seq_count.second = seq - 2;
            }
        }

        player_connections[three_seq_count.first] += three_seq_count.second;
    }

    // Count the 3 symbol connections in each column
    for (int i = 0; i < 5; i++)
    {
        int seq = 0;
        char seq_char = 0;
        pair<char, int> three_seq_count = {0, 0};

        for (int j = 0; j < 5; j++)
        {
            if (board[j][i] == seq_char)
            {
                seq++;
            }
            else
            {
                seq_char = board[j][i];
                seq = 1;
            }

            if (seq >= 3)
            {
                three_seq_count.first = seq_char;
                three_seq_count.second = seq - 2;
            }
        }

        player_connections[three_seq_count.first] += three_seq_count.second;
    }

    // ----- Diagonals -----
    // Count the 3 symbol connections in the main diagonals
    for (int i = -2; i <= 2; i++)
    {
        int seq = 0;
        char seq_char = 0;
        pair<char, int> three_seq_count = {0, 0};

        for (int x = 0; x < 5; x++)
        {
            int y = x - i;

            if (y >= 0 && y <= 4)
            {
                if (board[x][y] == seq_char)
                {
                    seq++;
                }
                else
                {
                    seq_char = board[x][y];
                    seq = 1;
                }

                if (seq >= 3)
                {
                    three_seq_count.first = seq_char;
                    three_seq_count.second = seq - 2;
                }
            }
        }

        player_connections[three_seq_count.first] += three_seq_count.second;
    }

    // Count the 3 symbol connections in the anti-main diagonals
    for (int i = 2; i <= 6; i++)
    {
        int seq = 0;
        char seq_char = 0;
        pair<char, int> three_seq_count = {0, 0};

        for (int x = 0; x < 5; x++)
        {
            int y = i - x;

            if (y >= 0 && y <= 4)
            {
                if (board[x][y] == seq_char)
                {
                    seq++;
                }
                else
                {
                    seq_char = board[x][y];
                    seq = 1;
                }

                if (seq >= 3)
                {
                    three_seq_count.first = seq_char;
                    three_seq_count.second = seq - 2;
                }
            }
        }

        player_connections[three_seq_count.first] += three_seq_count.second;
    }

    for (auto player : player_connections)
    {
        total_connections_count += player.second;
    }
}

bool FiveByFive_Board::is_win(Player<char> *player)
{
    if (n_moves != 24)
        return false;

    count_connections();
    auto sym = player->get_symbol();

    // Check the win condition when the grid is full
    if (n_moves == 24 && 2 * player_connections[player->get_symbol()] > total_connections_count)
        return true;

    return false;
}

bool FiveByFive_Board::is_lose(Player<char> *player)
{
    if (n_moves != 24)
        return false;

    auto sym = player->get_symbol();

    // Check the lose condition when the grid is full
    if (n_moves == 24 && 2 * player_connections[player->get_symbol()] < total_connections_count)
        return true;

    return false;
}

bool FiveByFive_Board::is_draw(Player<char> *player)
{
    return (n_moves == 24 && !is_win(player));
}

bool FiveByFive_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}