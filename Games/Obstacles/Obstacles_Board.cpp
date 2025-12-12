#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Obstacles_Board.h"

using namespace std;

/**
 * @class Obstacles_Board
 * @brief Game board implementation for Obstacles Tic-Tac-Toe variant.
 *
 * Obstacles_Board extends the base Board class to implement a 6x6 Tic-Tac-Toe game
 * where random obstacle cells ('#') are placed after each move. When a player places
 * a mark, two random empty cells are filled with obstacles. Win condition is still
 * four consecutive marks in any direction (rows, columns, diagonals).
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for Obstacles_Board.
 *
 * Initializes a 6x6 Obstacles board with all cells empty.
 * Sets all cells to the blank_symbol (' ') to start the game.
 * The move counter (n_moves) is inherited from Board and starts at 0.
 * The last_move pair tracks the most recent move placement for win checking.
 */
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

/**
 * @brief Checks if the player has won the game.
 *
 * In Obstacles Tic-Tac-Toe, a player wins by getting four consecutive symbols
 * horizontally, vertically, or diagonally on the 6x6 board.
 * Obstacles ('#') block line of sight and prevent winning.
 * To optimize performance, checks only relative to the last move made.
 *
 * @param player Pointer to the Player<char> whose win condition is being checked.
 *               The player's symbol determines which marks to look for.
 *
 * @return true if the player has four consecutive symbols in any direction
 *         from the last move, false otherwise
 *
 * @note Checks all 4 axes (horizontal, vertical, two diagonals)
 * @note Obstacles ('#') act as barriers and stop win condition detection
 * @see is_draw for draw condition
 * @see game_is_over for overall game termination
 */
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

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs when the board is full (36 moves = 6x6 board)
 * and neither player has achieved four in a row.
 *
 * @param player Pointer to the Player<char> whose status is being checked.
 *               Used to verify if the player has won.
 *
 * @return true if all cells are filled and no player has won, false otherwise
 *
 * @note Draw is only checked after the board is full (n_moves == 36)
 * @see is_win for win condition
 * @see game_is_over for overall game termination
 */
bool Obstacles_Board::is_draw(Player<char> *player)
{
    return (n_moves == 36 && !is_win(player));
}

/**
 * @brief Checks if the game has ended.
 *
 * The game ends when either:
 * - A player achieves four in a row (wins)
 * - The board is full with no winner (draw)
 *
 * @param player Pointer to the Player<char> whose game status is being checked.
 *
 * @return true if the game is over (by win or draw), false if game continues
 *
 * @see is_win for win condition
 * @see is_draw for draw condition
 */
bool Obstacles_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}
