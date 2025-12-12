#include "Pyramid_UI.h"
#include "Pyramid_AI.h"
#include "../../Display.h"

#include <iostream>
#include <limits>
#include <vector>

using namespace std;

/**
 * @class Pyramid_UI
 * @brief User interface for the Pyramid Tic-Tac-Toe game variant.
 *
 * Pyramid_UI handles all user input and output for the Pyramid game.
 * It manages both human and computer player moves, with computer players using
 * minimax AI to determine optimal moves.
 *
 * @see Pyramid_Board for the game logic
 * @see Pyramid_AI for the AI implementation
 * @see UI for the base class
 */

/**
 * @brief Constructor for Pyramid_UI.
 *
 * Initializes the UI with the game title describing the pyramid goal.
 */
Pyramid_UI::Pyramid_UI()
    : UI<char>("Welcome to Pyramid Tic-Tac-Toe! Reach the apex with three in a row.", 3) {}

/**
 * @brief Creates a player of the specified type.
 *
 * Factory method that creates either a human or computer player.
 *
 * @param name Reference to a string containing the player's name.
 * @param symbol The character symbol ('X' or 'O').
 * @param type The type of player (HUMAN or COMPUTER).
 *
 * @return Pointer to the newly created Player<char> object.
 */
Player<char> *Pyramid_UI::create_player(string &name, char symbol, PlayerType type)
{
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}

/**
 * @brief Retrieves the next move from a player.
 *
 * Gets the player's next move based on the player type:
 * - For HUMAN players: prompts for input of x and y coordinates (row 0-2, column 0-4)
 * - For COMPUTER players: uses minimax AI algorithm to determine optimal move
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *
 * @return Pointer to a Move<char> representing the player's move.
 *         The move contains coordinates and the player's symbol (X or O).
 *
 * @see Move for the move class
 * @see Pyramid_AI for the AI algorithm
 * @note Human players are guided to only enter valid pyramid cells
 */
Move<char> *Pyramid_UI::get_move(Player<char> *player)
{
    int x = 0;
    int y = 0;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nEnter row (0-2) and column (0-4) : ";
        cin >> x >> y;

        while (!cin)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter two integers (row column): ";
            cin >> x >> y;
        }
    }
    else
    {
        // AI or COMPUTER player - use minimax
        Board<char> *board = player->get_board_ptr();
        Pyramid_Board *pyramid_board = dynamic_cast<Pyramid_Board *>(board);

        if (pyramid_board)
        {
            // Create a temporary opponent player for AI calculation
            char opp_symbol = (player->get_symbol() == 'X') ? 'O' : 'X';
            Player<char> temp_opp("Opponent", opp_symbol, PlayerType::COMPUTER);

            // Get best move from AI (depth 9 = full search for pyramid)
            Move<char> *best_move = Pyramid_AI::get_best_move(
                pyramid_board,
                player,
                &temp_opp,
                Pyramid_AI::DEFAULT_DEPTH);

            if (best_move)
            {
                return best_move;
            }
        }

        // Fallback to random if AI fails or board cast fails
        auto matrix = board->get_board_matrix();
        vector<pair<int, int>> choices;
        for (int r = 0; r < board->get_rows(); ++r)
        {
            for (int c = 0; c < board->get_columns(); ++c)
            {
                if (matrix[r][c] == '.')
                {
                    choices.emplace_back(r, c);
                }
            }
        }

        if (!choices.empty())
        {
            const auto pick = choices[rand() % choices.size()];
            x = pick.first;
            y = pick.second;
        }
    }

    return new Move<char>(x, y, player->get_symbol());
}

void Pyramid_UI::display_board_matrix(const vector<vector<char>> &matrix) const{
    Display::display_board(matrix, BoardShape::PYRAMID, 'X', 'O', '.');
}
