#include <iostream>
#include <iomanip>
#include <cctype>
#include "XO_Board.h"

using namespace std;

/**
 * @class X_O_Board
 * @brief Game board implementation for standard Tic-Tac-Toe variant.
 *
 * X_O_Board extends the base Board class to implement classic 3x3 Tic-Tac-Toe.
 * A player wins by getting three consecutive symbols (X or O) in any row,
 * column, or diagonal. A draw occurs when the board is full with no winner.
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for X_O_Board.
 *
 * Initializes a 3x3 standard board with all cells empty.
 * Sets all cells to the blank_symbol (' ') to start the game.
 * The move counter (n_moves) is inherited from Board and starts at 0.
 */
X_O_Board::X_O_Board() : Board(3, 3)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

/**
 * @brief Updates the board with a new move or undoes a move.
 *
 * Applies a move to the Tic-Tac-Toe board. A move is valid only if the target
 * cell is empty and coordinates are within bounds (0-2).
 *
 * Rules:
 * - A move can be placed on an empty cell (blank_symbol) or as an undo (mark == 0)
 * - When mark == 0, the move at (x, y) is undone and the cell is cleared
 * - When a normal move is made, the mark is placed on the board (converted to uppercase)
 *
 * @param move Pointer to a Move<char> object containing:
 *             - x: row coordinate (0-2)
 *             - y: column coordinate (0-2)
 *             - symbol: the player's mark ('X' or 'O'), or 0 to undo
 *
 * @return true if the move was successfully applied or undone, false if invalid
 *         (move is out of bounds or cell is already occupied)
 *
 * @see Move for the move class
 * @note Uppercase conversion ensures consistent board representation
 */
bool X_O_Board::update_board(Move<char> *move)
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
 * @brief Checks if the player has won the game.
 *
 * In standard Tic-Tac-Toe, a player wins by getting three consecutive symbols
 * in any row, column, or diagonal.
 *
 * @param player Pointer to the Player<char> whose win condition is being checked.
 *               The player's symbol determines which marks to look for.
 *
 * @return true if the player has three consecutive symbols in any row, column, or diagonal,
 *         false otherwise
 *
 * @see is_draw for draw condition
 * @see game_is_over for overall game termination
 */
bool X_O_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();

    auto all_equal = [&](char a, char b, char c)
    {
        return a == b && b == c && a != blank_symbol;
    };

    // Check rows and columns
    for (int i = 0; i < rows; ++i)
    {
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

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs when all 9 cells are filled (n_moves == 9) and neither
 * player has achieved three in a row.
 *
 * @param player Pointer to the Player<char> whose status is being checked.
 *               Used to verify if the player has won.
 *
 * @return true if all cells are filled and no player has won, false otherwise
 *
 * @see is_win for win condition
 * @see game_is_over for overall game termination
 */
bool X_O_Board::is_draw(Player<char> *player)
{
    return (n_moves == 9 && !is_win(player));
}

/**
 * @brief Checks if the game has ended.
 *
 * The game ends when either:
 * - A player achieves three in a row (wins)
 * - All nine cells are filled with no winner (draw)
 *
 * @param player Pointer to the Player<char> whose game status is being checked.
 *
 * @return true if the game is over (by win or draw), false if game continues
 *
 * @see is_win for win condition
 * @see is_draw for draw condition
 */
bool X_O_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}