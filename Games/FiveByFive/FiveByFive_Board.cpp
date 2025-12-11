#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "FiveByFive_Board.h"

using namespace std;

/**
 * The FiveByFive_Board constructor initializes a 5x5 board with all cells set to a blank symbol.
 */
FiveByFive_Board::FiveByFive_Board() : Board(5, 5)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

/**
 * The function `update_board` in C++ validates and applies a move on a 5x5 board based on the provided
 * coordinates and symbol.
 *
 * @param move The `update_board` function takes a `Move` object as a parameter. The `Move` class seems
 * to have methods `get_x()`, `get_y()`, and `get_symbol()` to retrieve the x-coordinate, y-coordinate,
 * and symbol of the move, respectively.
 *
 * @return The `update_board` function returns a boolean value. It returns `true` if the move was
 * successfully applied (either marking a position on the board or undoing a move), and it returns
 * `false` if the move is invalid (out of bounds or trying to mark a position that is already taken).
 */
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

/**
 * The function `count_connections` in C++ counts the number of 3-symbol connections in rows, columns,
 * and diagonals on a 5x5 board.
 */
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

/**
 * The function checks if a player has won on a 5x5 board based on the number of connections made.
 *
 * @param player It looks like the `is_win` function is checking for a win condition in a game on a 5x5
 * board. The `Player` class is templated with `char` type, and the `player` parameter is an instance
 * of this class representing a player in the game.
 *
 * @return The function `is_win` returns a boolean value indicating whether the player has won on a 5x5
 * board. If the number of moves is not equal to 24, it returns false. If the number of moves is 24 and
 * the player has more than half of the total connections on the board, it returns true indicating a
 * win for the player. Otherwise, it returns false.
 */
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

/**
 * The function checks if a player has lost in a game on a 5x5 board.
 *
 * @param player It looks like the `is_lose` function is checking for a lose condition in a game on a
 * 5x5 board. The function takes a `Player<char>* player` as a parameter. The `Player` class seems to
 * be a template class that takes a `char` type as
 *
 * @return The function `is_lose` will return `true` if the number of moves is 24 and the player's
 * connections are less than half of the total possible connections on the board. Otherwise, it will
 * return `false`.
 */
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

/**
 * The function checks if the game is a draw by verifying if the number of moves is 24 and there is no
 * win for the player.
 *
 * @param player The `player` parameter is a pointer to an object of type `Player<char>`.
 *
 * @return The function `is_draw` is returning a boolean value. It checks if the number of moves made
 * on the board is 24 and if the player has not won yet. If both conditions are true, it returns
 * `true`, indicating that the game is a draw. Otherwise, it returns `false`.
 */
bool FiveByFive_Board::is_draw(Player<char> *player)
{
    return (n_moves == 24 && !is_win(player));
}

/**
 * The function checks if the game is over by determining if a player has won or if the game is a draw.
 *
 * @param player Player<char> *player is a pointer to an object representing a player in the game. The
 * player object contains information about the player, such as their symbol (char) and possibly other
 * attributes related to the game.
 *
 * @return The function `game_is_over` is returning a boolean value, which is determined by the logical
 * OR operation between the results of the functions `is_win(player)` and `is_draw(player)`.
 */
bool FiveByFive_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}