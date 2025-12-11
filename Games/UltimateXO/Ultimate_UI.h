/**
 * @file Ultimate_UI.h
 * @brief User Interface for Ultimate Tic-Tac-Toe
 * @author The Whole Team
 * @date 2025
 * @version 1.0
 *
 * @details
 * Handles the complex visualization required for a 9x9 board.
 * Uses ANSI color codes to distinguish between the 9 different sub-boards
 * to make the grid readable in a terminal environment.
 */

#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

/**
 * @class Ultimate_UI
 * @brief UI Handler for Ultimate Tic-Tac-Toe
 */
class Ultimate_UI : public UI<char>
{

private:
    /**
     * @brief ANSI color codes for the 9 sub-boards
     *
     * Assigns a distinct background color to each of the 3x3 zones
     * (Top-Left, Top-Center, etc.) to visually separate them.
     */
    const vector<string> board_colors = {
        "\033[48;5;17m", // Dark Blue (top-left)
        "\033[48;5;22m", // Dark Green (top-center)
        "\033[48;5;52m", // Dark Red (top-right)
        "\033[48;5;58m", // Dark Orange (middle-left)
        "\033[48;5;53m", // Purple (middle-center)
        "\033[48;5;54m", // Violet (middle-right)
        "\033[48;5;24m", // Cyan (bottom-left)
        "\033[48;5;94m", // Brown (bottom-center)
        "\033[48;5;89m"  // Magenta (bottom-right)
    };
    const string reset_color = "\033[0m"; ///< Resets terminal color
    const string text_color = "\033[97m"; ///< Bright white for text visibility

    /**
     * @brief Determines the color index for a specific cell (row, col)
     * @param row Global row index (0-8)
     * @param col Global col index (0-8)
     * @return The ANSI string for the background color
     */
    string get_cell_color(int row, int col) const;

public:
    /**
     * @brief Constructs the Ultimate UI
     */
    Ultimate_UI();

    /**
     * @brief Destroys the UI
     */
    ~Ultimate_UI() {};

    /**
     * @brief Creates a player for Ultimate Tic-Tac-Toe
     * @param name Player name
     * @param symbol Player symbol
     * @param type PlayerType
     * @return Pointer to new Player
     */
    Player<char> *create_player(string &name, char symbol, PlayerType type);

    /**
     * @brief Prompts user for a move
     * @param player Current player
     * @return Pointer to Move object
     */
    virtual Move<char> *get_move(Player<char> *player);

    /**
     * @brief Custom display function for the 9x9 colored grid
     * @param matrix The 9x9 board state
     *
     * @details
     * Overrides the default display to print the board with the
     * predefined background colors for each sub-section.
     */
    virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
};