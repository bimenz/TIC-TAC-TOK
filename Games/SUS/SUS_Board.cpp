#include <iostream>
#include <iomanip>
#include <cctype>
#include "SUS_Board.h"

using namespace std;

/**
 * @class SUS_Board
 * @brief Game board implementation for SUS (suspicion) Tic-Tac-Toe variant.
 *
 * SUS_Board extends the base Board class to implement a scoring-based Tic-Tac-Toe game
 * where players compete by forming the word "SUS" (S-U-S) in rows, columns, or diagonals.
 * A player earns a point for each SUS combination they create. The player with more than
 * half of all SUS combinations when the board fills wins.
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for SUS_Board.
 *
 * Initializes a 3x3 SUS board with all cells empty.
 * Sets all cells to the blank_symbol (' ') to start the game.
 * The move counter (n_moves) is inherited from Board and starts at 0.
 * SUS counts are tracked per player in pl_sus_count map.
 */
SUS_Board::SUS_Board() : Board(3, 3)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

/**
 * @brief Updates the board with a new move or undoes a move.
 *
 * Applies a move to the SUS board. A move is valid only if the target cell
 * is empty and coordinates are within bounds (0-2).
 *
 * Rules:
 * - A move can be placed on an empty cell (blank_symbol) or as an undo (mark == 0)
 * - When mark == 0, the move at (x, y) is undone and the cell is cleared
 * - When a normal move is made, the mark is placed on the board (converted to uppercase)
 * - Players must place S or U characters only
 *
 * @param move Pointer to a Move<char> object containing:
 *             - x: row coordinate (0-2)
 *             - y: column coordinate (0-2)
 *             - symbol: the player's mark ('S' or 'U'), or 0 to undo
 *
 * @return true if the move was successfully applied or undone, false if invalid
 *         (move is out of bounds or cell is already occupied)
 *
 * @see Move for the move class
 * @note Uppercase conversion ensures case-insensitive board representation
 */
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

/**
 * @brief Counts SUS combinations on the board after each move.
 *
 * Scans all rows, columns, and diagonals for SUS patterns (S-U-S).
 * Updates player's SUS count based on formations they've created.
 *
 * @param player Pointer to the Player<char> whose SUS count is being updated.
 *
 * @note Only called after each move to track score changes
 * @note SUS patterns are case-sensitive to uppercase S and U
 */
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

/**
 * @brief Checks if the player has won the game.
 *
 * In SUS variant, a player wins when the board is full (9 moves) and that player
 * has created more than half of the total SUS combinations on the board.
 *
 * @param player Pointer to the Player<char> whose win condition is being checked.
 *
 * @return true if board is full and player has more than half of SUS count,
 *         false otherwise
 *
 * @see count_sus for SUS counting logic
 * @see is_draw for draw condition
 * @see game_is_over for overall game termination
 */
bool SUS_Board::is_win(Player<char> *player)
{
    // Update the count after each move
    count_sus(player);

    // Check the win condition when the grid is full
    if (n_moves == 9 && 2 * pl_sus_count[player->get_symbol()] > current_sus_count)
        return true;

    return false;
}

/**
 * @brief Checks if the player has lost the game.
 *
 * In SUS variant, a player loses when the board is full (9 moves) and that player
 * has created less than half of the total SUS combinations on the board.
 *
 * @param player Pointer to the Player<char> whose loss condition is being checked.
 *
 * @return true if board is full and player has less than half of SUS count,
 *         false otherwise
 *
 * @see is_win for win condition
 */
bool SUS_Board::is_lose(Player<char> *player)
{
    // Check the win condition when the grid is full
    if (n_moves == 9 && 2 * pl_sus_count[player->get_symbol()] < current_sus_count)
        return true;

    return false;
}

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs when all 9 cells are filled (n_moves == 9) and the current player
 * has not won (does not have more than half of SUS count).
 *
 * @param player Pointer to the Player<char> whose status is being checked.
 *               Used to verify if the player has won.
 *
 * @return true if the board is full and no player has won, false otherwise
 *
 * @see is_win for win condition
 * @see game_is_over for overall game termination
 */
bool SUS_Board::is_draw(Player<char> *player)
{
    return (n_moves == 9 && !is_win(player));
}

/**
 * @brief Checks if the game has ended.
 *
 * The game ends when either:
 * - A player has more SUS count than opponent (wins)
 * - The board is full with equal or less SUS (draw/loss)
 *
 * @param player Pointer to the Player<char> whose game status is being checked.
 *
 * @return true if the game is over, false if game continues
 *
 * @see is_win for win condition
 * @see is_draw for draw condition
 */
bool SUS_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}