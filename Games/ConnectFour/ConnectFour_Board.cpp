#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "ConnectFour_Board.h"

using namespace std;

/**
 * The ConnectFour_Board constructor initializes a 6x7 board with all cells set to a blank symbol.
 */
ConnectFour_Board::ConnectFour_Board() : Board(6, 7)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

/**
 * The function `update_board` updates the Connect Four board with a move if it is valid.
 *
 * @param move The `Move` class seems to be a template class that takes a `char` type parameter. In the
 * `update_board` function, it receives a pointer to an object of type `Move<char>`. This object
 * contains information about a move in a Connect Four game, such as the column (`
 *
 * @return The update_board function returns a boolean value - true if the move was successfully
 * applied to the board, and false if the move was invalid and not applied.
 */
bool ConnectFour_Board::update_board(Move<char> *move)
{
    int y = move->get_y();
    char mark = move->get_symbol();
    int &x = Height[y];
    // Validate move and apply if valid
    if (!(y < 0 || y >= columns) && x < 6)
    {
        board[5 - x][y] = mark;
        lst_move = {5 - x, y};
        x++;
        n_moves++;
        return true;
    }
    return false;
}

/**
 * The function `is_win` checks if a player has won in a Connect Four game by examining the board for a
 * sequence of four matching symbols in a row, column, or diagonal.
 *
 * @param player The `player` parameter in the `is_win` function is an object of type `Player<char>`.
 * It represents a player in the Connect Four game and holds information about the player, such as
 * their symbol (char type).
 *
 * @return The function `is_win` returns a boolean value. It returns `true` if the player represented
 * by the symbol has won the game (i.e., has connected four symbols in a row horizontally, vertically,
 * or diagonally), and `false` otherwise.
 */
bool ConnectFour_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();
    auto [x, y] = lst_move;
    int cx, cy;
    int ConnectedCells[4] = {1, 1, 1, 1};
    for (int i = 0; i < 4; i++)
    {
        for (auto sign : {-1, 1})
        {
            cx = x + sign * dx[i], cy = y + sign * dy[i];
            for (int j = 0; j < 3; j++)
            {
                if (cx < 0 || cx >= 6 || cy < 0 || cy >= 7 || board[cx][cy] != sym)
                    break;
                ConnectedCells[i]++;
                cx += sign * dx[i], cy += sign * dy[i];
            }
        }
    }
    for (int i = 0; i < 4; i++)
        if (ConnectedCells[i] >= 4)
            return true;
    return false;
}

/**
 * The function checks if the game is a draw by verifying if the number of moves is 42 and there is no
 * win for the specified player.
 *
 * @param player The `player` parameter is an object of type `Player<char>`, which represents a player
 * in the Connect Four game. The `Player` class is a template class that takes a type parameter, in
 * this case, `char`. This player object likely stores information about the player, such as their
 *
 * @return The function `is_draw` is returning a boolean value. It returns true if the number of moves
 * is equal to 42 and the player has not won the game, indicating that the game is a draw. Otherwise,
 * it returns false.
 */
bool ConnectFour_Board::is_draw(Player<char> *player)
{
    return (n_moves == 42 && !is_win(player));
}

/**
 * The function checks if the game is over by determining if a player has won or if the game is a draw.
 *
 * @param player Player<char> *player is a pointer to an object representing a player in a Connect Four
 * game. The player object contains information about the player, such as their name, symbol (char),
 * and possibly other attributes related to the game.
 *
 * @return The function `game_is_over` is returning a boolean value, which is the result of the logical
 * OR operation between the functions `is_win(player)` and `is_draw(player)`.
 */
bool ConnectFour_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}