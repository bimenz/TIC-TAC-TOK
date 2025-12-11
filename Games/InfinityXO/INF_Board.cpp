#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "INF_Board.h"

using namespace std;

/**
 * @class INF_Board
 * @brief Game board implementation for Infinity XO variant.
 *
 * INF_Board extends the base Board class to implement the Infinity XO game variant.
 * In Infinity XO, players place marks on a 3x3 board, but marks are automatically removed
 * after a certain number of moves, creating a dynamic gameplay experience.
 *
 * The board uses:
 * - A queue to track move history for removal (FIFO basis)
 * - A counter to determine when to remove the oldest move
 * - Standard Tic-Tac-Toe win condition detection (three in a row)
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for INF_Board.
 *
 * Initializes a 3x3 Infinity XO board with all cells empty.
 * Sets all cells to the blank_symbol ('.').\n
 * Initializes the move queue and counter to 0.
 */
INF_Board::INF_Board() : Board(3, 3)
{
    // Initialize all cells with blank_symbol ('.')
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

/**
 * @brief Updates the board with a new move or removes an old move.
 *
 * Applies a move to the board and manages the move history queue.
 * In Infinity XO, every 3 moves, the oldest move is automatically removed (FIFO).
 *
 * Rules:
 * - A move can be placed on an empty cell (blank_symbol) or as an undo (mark == 0)
 * - When mark == 0, the move at (x, y) is undone and removed from the queue
 * - When a normal move is made:
 *   - The mark is placed on the board (converted to uppercase)
 *   - The move coordinates are added to the queue
 *   - Every third move, the oldest queued move is removed from the board
 *
 * @param move Pointer to a Move<char> object containing:
 *             - x: row coordinate (0-2)
 *             - y: column coordinate (0-2)
 *             - symbol: the player's mark ('X' or 'O'), or 0 to undo
 *
 * @return true if the move was successfully applied, false otherwise.
 *         A move fails if:
 *         - Coordinates are out of bounds (x < 0, x >= 3, y < 0, y >= 3)
 *         - The target cell is already occupied (for normal moves)
 *
 * @note The move counter (n_moves) is incremented for normal moves and decremented for undo moves.
 * @note Symbols are converted to uppercase using toupper().
 * @note The queue tracks positions for automatic removal after every 3 moves.
 *
 * @see Move for move structure
 */
bool INF_Board::update_board(Move<char> *move)
{
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    // Validate coordinates are within bounds and cell is either empty or undo is requested
    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (board[x][y] == blank_symbol || mark == 0))
    {

        if (mark == 0)
        {
            // Undo move: clear the cell and decrement move counter
            n_moves--;
            board[x][y] = blank_symbol;
        }
        else
        {
            // Apply move: place mark on board and increment move counter
            n_moves++;
            board[x][y] = toupper(mark);
        }

        // Manage move queue for Infinity XO feature
        // Track the position for potential removal
        q.push({x, y});

        // Increment counter (wraps at 3)
        count = (count + 1) % 3;

        // After every 3 moves, remove the oldest move from the board (FIFO)
        if (!q.empty() && count % 3 == 0)
        {
            auto [a, b] = q.front();    // Get oldest move position
            q.pop();                    // Remove from queue
            n_moves--;                  // Decrement move counter
            board[a][b] = blank_symbol; // Clear the cell
        }
        return true;
    }
    return false;
}

/**
 * @brief Checks if the specified player has won the game.
 *
 * Determines win condition for Infinity XO by checking if the player has three
 * consecutive marks (horizontal, vertical, or diagonal).
 *
 * Win conditions are checked for:
 * - All 3 rows (horizontal)
 * - All 3 columns (vertical)
 * - Main diagonal (top-left to bottom-right)
 * - Anti-diagonal (top-right to bottom-left)
 *
 * @param player Pointer to the Player<char> to check for a win.
 *               The player's symbol is retrieved to verify matches on the board.
 *
 * @return true if the player has achieved three consecutive marks in any direction,
 *         false otherwise.
 *
 * @note Empty cells (blank_symbol) do not count as a win.
 * @note A player must have their specific symbol (not just any non-blank symbol).
 *
 * @see Player for player class
 */
bool INF_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();

    /**
     * @brief Lambda function to check if three consecutive cells are equal and non-blank.
     * @param a First cell value
     * @param b Second cell value
     * @param c Third cell value
     * @return true if all three are equal and not blank_symbol, false otherwise
     */
    auto all_equal = [&](char a, char b, char c)
    {
        return a == b && b == c && a != blank_symbol;
    };

    // Check all rows and columns for three consecutive matching symbols
    for (int i = 0; i < rows; ++i)
    {
        // Check row i for three consecutive matching symbols matching player's symbol
        if ((all_equal(board[i][0], board[i][1], board[i][2]) && board[i][0] == sym) ||
            // Check column i for three consecutive matching symbols matching player's symbol
            (all_equal(board[0][i], board[1][i], board[2][i]) && board[0][i] == sym))
            return true;
    }

    // Check main diagonal (top-left to bottom-right)
    // Check anti-diagonal (top-right to bottom-left)
    if ((all_equal(board[0][0], board[1][1], board[2][2]) && board[1][1] == sym) ||
        (all_equal(board[0][2], board[1][1], board[2][0]) && board[1][1] == sym))
        return true;

    // No win condition met
    return false;
}

/**
 * @brief Checks if the game has ended in a draw.
 *
 * In Infinity XO, a draw occurs when all 9 cells are filled (n_moves == 9)
 * AND the specified player has not won.
 *
 * @param player Pointer to the Player<char> to check against for a win.
 *               Used to ensure no player has achieved a winning condition.
 *
 * @return true if the board is full (9 moves made) and the player has not won,
 *         false otherwise.
 *
 * @note The board must be full for a draw to be possible.
 * @note Even if one player wins, a draw is not possible (winning takes precedence).
 *
 * @see is_win for win condition checking
 */
bool INF_Board::is_draw(Player<char> *player)
{
    // Draw occurs when all moves are made (9) and neither player has won
    return (n_moves == 9 && !is_win(player));
}

/**
 * @brief Checks if the game has ended (win or draw).
 *
 * Determines if the Infinity XO game is complete by checking for either:
 * - A winning condition for the player, or
 * - A draw condition
 *
 * @param player Pointer to the Player<char> to evaluate for game-ending conditions.
 *
 * @return true if the player has won or the game is a draw, false if game is ongoing.
 *
 * @note This method is used by the game manager to determine when to exit the game loop.
 *
 * @see is_win for win condition
 * @see is_draw for draw condition
 */
bool INF_Board::game_is_over(Player<char> *player)
{
    // Game is over if player wins or game is a draw
    return is_win(player) || is_draw(player);
}