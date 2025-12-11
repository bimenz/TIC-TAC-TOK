#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Diamond_Board.h"

using namespace std;

/**
 * The function `IsValidCell` checks if a cell with coordinates (x, y) is within a certain distance
 * from the center (3, 3).
 *
 * @param x The `x` parameter in the `IsValidCell` function represents the x-coordinate of a cell in a
 * grid.
 * @param y The `y` parameter in the `IsValidCell` function represents the y-coordinate of a cell in a
 * grid. The function checks if the cell at coordinates `(x, y)` is valid based on a specific
 * condition.
 *
 * @return The function `IsValidCell` returns a boolean value indicating whether the cell at
 * coordinates (x, y) is valid.
 */
bool IsValidCell(int x, int y)
{
    return (abs(x - 3) + abs(y - 3) <= 3);
}

/**
 * The Diamond_Board constructor initializes a 7x7 board with blank symbols, filling invalid cells with
 * '#' symbols.
 */
Diamond_Board::Diamond_Board() : Board(7, 7)
{
    // Initialize all cells with blank_symbol
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (IsValidCell(i, j))
                board[i][j] = blank_symbol;
            else
                board[i][j] = '#';
        }
    }
}

/**
 * The function `update_board` in C++ validates and applies a move on a diamond-shaped board.
 *
 * @param move The `update_board` function in the provided code snippet takes a `Move<char>*` pointer
 * as a parameter. The `Move` class template is parameterized with `char`, indicating that it deals
 * with moves containing characters.
 *
 * @return The `update_board` function returns a boolean value. It returns `true` if the move was
 * successfully applied (either applied or undone), and `false` if the move was invalid and not
 * applied.
 */
bool Diamond_Board::update_board(Move<char> *move)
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
            lst_move = {x, y};
            board[x][y] = toupper(mark);
        }
        return true;
    }
    return false;
}

/**
 * The function `is_win` in the `Diamond_Board` class checks if a player has won by forming a line of
 * at least 3 symbols in a row in multiple directions on the board.
 *
 * @param player The `player` parameter in the `is_win` function represents the player who made the
 * last move on the Diamond Board. The function checks if this player has won the game based on the
 * current state of the board and the last move made.
 *
 * @return The function `is_win` returns a boolean value. It returns `true` if the player has won the
 * game based on the current board state and the last move made, otherwise it returns `false`.
 */
bool Diamond_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();
    auto [x, y] = lst_move;

    int dx[4] = {0, 1, 1, 1};
    int dy[4] = {1, 0, 1, -1};

    int line_lengths[4] = {1, 1, 1, 1};

    for (int i = 0; i < 4; i++)
    {
        for (int sign : {-1, 1})
        {
            int cx = x + sign * dx[i];
            int cy = y + sign * dy[i];

            while (IsValidCell(cx, cy) && board[cx][cy] == sym)
            {
                line_lengths[i]++;
                cx += sign * dx[i];
                cy += sign * dy[i];
            }
        }
    }
    // if lst move made a new line check around that line for other lines to check if the player won
    vector<int> valid_dirs;
    for (int i = 0; i < 4; i++)
    {
        if (line_lengths[i] >= 3)
        {
            valid_dirs.push_back(i);
        }
    }

    if (valid_dirs.empty())
        return false;

    for (int dir : valid_dirs)
    {
        vector<pair<int, int>> cells_in_line;
        cells_in_line.push_back({x, y});

        // Get all cells in this line
        for (int sign : {-1, 1})
        {
            int cx = x + sign * dx[dir];
            int cy = y + sign * dy[dir];

            while (IsValidCell(cx, cy) && board[cx][cy] == sym)
            {
                cells_in_line.push_back({cx, cy});
                cx += sign * dx[dir];
                cy += sign * dy[dir];
            }
        }

        int current_line_length = cells_in_line.size();

        for (auto [cell_x, cell_y] : cells_in_line)
        {
            for (int other_dir = 0; other_dir < 4; other_dir++)
            {
                if (other_dir == dir)
                    continue;

                int other_length = 1;
                for (int sign : {-1, 1})
                {
                    int cx = cell_x + sign * dx[other_dir];
                    int cy = cell_y + sign * dy[other_dir];

                    while (IsValidCell(cx, cy) && board[cx][cy] == sym)
                    {
                        other_length++;
                        cx += sign * dx[other_dir];
                        cy += sign * dy[other_dir];
                    }
                }

                if ((current_line_length >= 3 && other_length >= 4) ||
                    (current_line_length >= 4 && other_length >= 3))
                {
                    return true;
                }
            }
        }
    }

    return false;
}

/**
 * The function checks if the game is a draw by verifying if the number of moves is 25 and the player
 * has not won.
 *
 * @param player The `player` parameter is a pointer to an object of type `Player<char>`.
 *
 * @return The function `is_draw` is returning a boolean value. It returns true if the number of moves
 * is equal to 25 and the player has not won, otherwise it returns false.
 */
bool Diamond_Board::is_draw(Player<char> *player)
{
    return (n_moves == 25 && !is_win(player));
}

/**
 * The function `game_is_over` in the `Diamond_Board` class checks if the game is over by determining
 * if a player has won or if the game is a draw.
 *
 * @param player The `player` parameter is a pointer to an object of type `Player<char>`.
 *
 * @return The `game_is_over` function is returning a boolean value, which is determined by the result
 * of the `is_win(player)` or `is_draw(player)` functions.
 */
bool Diamond_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}