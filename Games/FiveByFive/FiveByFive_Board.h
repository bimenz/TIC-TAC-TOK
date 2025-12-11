/**
 * @file FiveByFive_Board.h
 * @brief 5x5 Tic-Tac-Toe board implementation with connection counting
 * @author Youssef Saleh @nerdev1
 * @date 2025
 * @version 1.0
 *
 * @details
 * This game variant uses a 5x5 board where the winner is determined by counting
 * the number of 3-in-a-row sequences each player achieves. The player with more
 * than half of the total connections wins when all 24 moves are made (one cell
 * remains empty).
 *
 * @section rules Game Rules
 * - Board size: 5x5 grid
 * - Total moves: 24 (one cell remains empty)
 * - Win condition: Player has more than 50% of all 3-in-a-row connections
 * - Connections are counted in rows, columns, and diagonals
 * - Each group of 3 consecutive identical symbols counts as 1 connection
 *
 * @section example Example
 * If the final board has:
 * - Player X: 5 connections
 * - Player O: 3 connections
 * - Total: 8 connections
 * Then X wins because 5 > 4 (more than half of 8)
 */

#pragma once
#include "../../BoardGame_Classes.h"
#include <map>
#include <utility>

using namespace std;

/**
 * @class FiveByFive_Board
 * @brief Implements the 5x5 Tic-Tac-Toe game board with connection counting logic
 *
 * This class manages a 5x5 game board and counts 3-in-a-row sequences (connections)
 * to determine the winner. The game ends after 24 moves, and the player with
 * more than half of all connections wins.
 *
 * @par Connection Counting Algorithm
 * The board scans for sequences of 3 or more identical symbols in:
 * - All 5 rows (horizontal)
 * - All 5 columns (vertical)
 * - All main diagonals (top-left to bottom-right)
 * - All anti-diagonals (top-right to bottom-left)
 *
 * @par Implementation Notes
 * - Inherits from Board<char> using 'X' and 'O' as symbols
 * - Maintains a map to track each player's connection count
 * - Uses blank_symbol (' ') to represent empty cells
 * - Total moves are tracked to determine game end (24 moves)
 *
 * @see Board
 */
class FiveByFive_Board : public Board<char>
{
private:
    /**
     * @brief Character representing an empty cell
     *
     * Used to initialize the board and check if a cell is available for moves.
     */
    char blank_symbol = ' ';

    /**
     * @brief Maps player symbols to their connection counts
     *
     * Key: Player symbol ('X' or 'O')
     * Value: Number of 3-in-a-row connections achieved by that player
     *
     * @warning Must be reset to {{'X', 0}, {'O', 0}} at the start of count_connections()
     * to prevent accumulation from previous calls.
     */
    map<char, int> player_connections = {{'X', 0}, {'O', 0}};

    /**
     * @brief Total number of connections found across all players
     *
     * Sum of all values in player_connections map. Used to determine
     * if a player has more than 50% of connections.
     *
     * @warning Must be reset to 0 at the start of count_connections()
     */
    int total_connections_count = 0;

public:
    /**
     * @brief Constructs a 5x5 board initialized with blank symbols
     *
     * Creates the game board and initializes all cells to blank_symbol (' ').
     * The board is ready for moves immediately after construction.
     */
    FiveByFive_Board();

    /**
     * @brief Updates the board with a player's move
     * @param move Pointer to Move object containing position (x,y) and symbol
     * @return true if move was valid and applied, false otherwise
     *
     * @par Validation Checks
     * - Position must be within board bounds (0-4 for both x and y)
     * - Target cell must contain blank_symbol
     * - If mark is 0, the move is undone (for AI algorithms)
     *
     * @par Side Effects
     * - Increments n_moves counter
     * - Converts symbol to uppercase before placing
     *
     * @note This implementation supports move undo by passing mark=0
     * which is useful for minimax and other AI algorithms.
     */
    bool update_board(Move<char> *move);

    /**
     * @brief Counts all 3-in-a-row connections on the board
     *
     * @par Algorithm
     * Scans the entire board in four directions:
     * 1. **Rows (horizontal)**: Checks all 5 rows for sequences
     * 2. **Columns (vertical)**: Checks all 5 columns for sequences
     * 3. **Main diagonals (\\ direction)**: Checks all diagonals from top-left to bottom-right
     * 4. **Anti-diagonals (/ direction)**: Checks all diagonals from top-right to bottom-left
     *
     * For each direction, it tracks consecutive identical symbols and counts
     * any sequence of 3 or more as a connection.
     *
     * @par Connection Counting Rules
     * - A sequence of 3 identical symbols = 1 connection
     * - A sequence of 4 identical symbols = 2 connections
     * - A sequence of 5 identical symbols = 3 connections
     * - Formula: connections = sequence_length - 2
     *
     * @warning This function must reset player_connections and total_connections_count
     * to zero at the start to prevent accumulation from previous calls.
     *
     * @post player_connections map contains fresh counts for 'X' and 'O'
     * @post total_connections_count equals sum of all player connections
     *
     * @par Example
     * For row "X X X O O":
     * - Finds sequence XXX (length 3)
     * - Adds 1 connection to player_connections['X']
     */
    void count_connections();

    /**
     * @brief Checks if the specified player has won
     * @param player Pointer to the player to check
     * @return true if player has more than 50% of total connections, false otherwise
     *
     * @par Win Condition
     * Player wins if: `(player_connections[symbol] * 2) > total_connections_count`
     *
     * This is equivalent to: `player_connections > total_connections / 2`
     *
     * @par Example
     * - Player X has 5 connections
     * - Player O has 3 connections
     * - Total = 8 connections
     * - Check: 5 * 2 = 10 > 8? Yes, X wins!
     *
     * @pre Game must have reached 24 moves (n_moves == 24)
     * @post count_connections() is called to update connection counts
     *
     * @note This function only checks win condition at move 24
     * Returns false for all earlier moves.
     */
    bool is_win(Player<char> *player);

    /**
     * @brief Checks if the specified player has lost
     * @param player Pointer to the player to check
     * @return true if player has less than 50% of total connections, false otherwise
     *
     * @par Lose Condition
     * Player loses if: `(player_connections[symbol] * 2) < total_connections_count`
     *
     * @warning This function does NOT call count_connections(). It relies on
     * the values set by a previous call to is_win() or count_connections().
     *
     * @pre Game must have reached 24 moves (n_moves == 24)
     * @pre count_connections() must have been called recently
     *
     * @note Returns false for all moves before move 24
     */
    bool is_lose(Player<char> *player);

    /**
     * @brief Checks if the game ended in a draw
     * @param player Pointer to a player (used for context)
     * @return true if game is at move 24 and player didn't win, false otherwise
     *
     * @par Draw Condition
     * Game is a draw when:
     * - All 24 moves have been made
     * - No player has more than 50% of connections (equal connections)
     *
     * @par Implementation
     * Currently checks: `n_moves == 24 AND NOT is_win(player)`
     *
     * This will return true when both players have equal connections,
     * but it also returns true for the losing player. GameManager
     * handles this by checking is_win() first for both players.
     *
     * @note Alternative implementation could be:
     * @code
     * return (n_moves == 24 && player_connections['X'] == player_connections['O']);
     * @endcode
     */
    bool is_draw(Player<char> *player);

    /**
     * @brief Checks if the game has ended
     * @param player Pointer to the player to check
     * @return true if game is over (win or draw), false if game continues
     *
     * @note This is a convenience function combining is_win() and is_draw()
     * The is_lose() condition is implicitly covered by these two checks.
     */
    bool game_is_over(Player<char> *player);
};