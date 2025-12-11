#include <iostream>
#include <iomanip>
#include <cctype> // for toupper()
#include "Memory_UI.h"

using namespace std;

/**
 * @class Memory_UI
 * @brief User interface for the Memory Tic-Tac-Toe game variant.
 *
 * Memory_UI handles all user input and output for the Memory Tic-Tac-Toe game.
 * It manages player interaction for both human and computer players,
 * and displays the game board in a hidden state (using '@' symbols) to enforce memory gameplay.
 * The actual positions are hidden from the players to increase game difficulty.
 *
 * @see Memory_Board for the game logic
 * @see UI for the base class
 */

/**
 * @brief Constructor for Memory_UI.
 *
 * Initializes the UI with a welcome message and sets the cell display width to 3.
 */
Memory_UI::Memory_UI() : UI<char>("Weclome to Memory TIC TAK TOE", 3) {}

/**
 * @brief Creates a player of the specified type.
 *
 * Factory method that creates either a human or computer player based on the type parameter.
 * Prints a message confirming the player creation.
 *
 * @param name Reference to a string containing the player's name.
 * @param symbol The character symbol representing this player on the board (typically 'X' or 'O').
 * @param type The type of player to create (HUMAN or COMPUTER).
 *
 * @return Pointer to the newly created Player<char> object.
 *         The caller is responsible for freeing this memory.
 *
 * @see PlayerType for available player types
 * @see Player for the player class
 */
Player<char> *Memory_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

/**
 * @brief Retrieves the next move from a player.
 *
 * Gets the player's next move based on the player type:
 * - For HUMAN players: prompts for input of x and y coordinates
 * - For COMPUTER players: generates random coordinates and the player's symbol
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *               Cannot be nullptr.
 *
 * @return Pointer to a Move<char> object representing the player's move.
 *         The move contains the x-coordinate, y-coordinate, and the player's symbol.
 *         The caller is responsible for freeing this memory.
 *
 * @note For human players, input validation should be performed by the caller.
 * @note For computer players, random coordinates are selected within the board bounds.
 *
 * @see Move for the move class
 * @see PlayerType to check player type
 */
Move<char> *Memory_UI::get_move(Player<char> *player)
{
    int x, y;

    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease enter your move x and y (0 to 2): ";
        cin >> x >> y; ///< Read x and y coordinates from user input
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        // Generate random coordinates within board bounds
        x = rand() % player->get_board_ptr()->get_rows();
        y = rand() % player->get_board_ptr()->get_columns();
    }
    return new Move<char>(x, y, player->get_symbol()); ///< Return move with player's symbol
}

/**
 * @brief Displays the game board with hidden cell contents for Memory gameplay.
 *
 * Overrides the base class method to display the board in a way suitable for Memory Tic-Tac-Toe.
 * Instead of showing the actual symbols placed on the board, it displays '@' for occupied cells
 * and blank spaces for empty cells, keeping the board state hidden to enforce memory gameplay.
 *
 * Format:
 * ```
 *      0   1   2
 *    ---------------
 *  0 | @ | @ |   |
 *    ---------------
 *  1 |   | @ |   |
 *    ---------------
 *  2 | @ |   |   |
 *    ---------------
 * ```
 *
 * @param matrix A constant reference to the 2D vector representing the board state.
 *               The actual cell contents are hidden from display.
 *
 * @return void - Output is sent directly to stdout.
 *
 * @note Empty cells are displayed as a blank space (' ')
 * @note Occupied cells are displayed as '@' regardless of the actual symbol
 * @note This method assumes the matrix is not empty and has consistent row sizes
 *
 * @see display_board_matrix in UI for the default implementation
 */
void Memory_UI::display_board_matrix(const vector<vector<char>> &matrix) const
{
    if (matrix.empty() || matrix[0].empty())
        return;

    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        cout << setw(cell_width + 1) << j; ///< Display column headers (0, 1, 2, ...)
    cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i)
    {
        cout << setw(2) << i << " |"; ///< Display row header
        for (int j = 0; j < cols; ++j)
        {
            // Display '@' for occupied cells (non-blank), ' ' for empty cells
            char sym = ((matrix[i][j] == ' ') ? ' ' : '@');
            cout << setw(cell_width) << sym << " |";
        }
        cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";
    }
    cout << endl;
}