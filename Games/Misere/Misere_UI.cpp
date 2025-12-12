
#include <iostream>
#include <iomanip>
#include "Misere_UI.h"
#include "Misere_AI.h"
#include "../../Display.h"


/**
 * @class Misere_UI
 * @brief User interface for the Misere Tic-Tac-Toe game variant.
 *
 * Misere_UI handles all user input and output for the Misere Tic-Tac-Toe game.
 * It manages player interaction for both human and computer players,
 * and displays the game board. In Misere, the goal is inverted: avoid getting
 * three in a row to win. Computer AI uses minimax algorithm for optimal play.
 *
 * @see Misere_Board for the game logic
 * @see Misere_AI for the AI implementation
 * @see UI for the base class
 */

/**
 * @brief Constructor for Misere_UI.
 *
 * Initializes the UI with a welcome message and sets the cell display width to 3.
 */
Misere_UI::Misere_UI() : UI<char>("Welcome to Misere Tic-Tac-Toe!", 3)
{
}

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
Player<char> *Misere_UI::create_player(string &name, char symbol, PlayerType type)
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
 * - For COMPUTER players: uses Misere_AI minimax algorithm to compute optimal move
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *               Cannot be nullptr.
 *
 * @return Pointer to a Move<char> object representing the player's move.
 *         The move contains the x-coordinate, y-coordinate, and the player's symbol.
 *         The caller is responsible for freeing this memory.
 *
 * @note For human players, input coordinates should be 0-2 for a 3x3 board.
 * @note For computer players, AI uses minimax to avoid losing (avoiding three-in-a-row).
 *
 * @see Move for the move class
 * @see Misere_AI for the AI implementation
 * @see PlayerType to check player type
 */
Move<char> *Misere_UI::get_move(Player<char> *player)
{
  int x, y;

  if (player->get_type() == PlayerType::HUMAN)
  {
    cout << "\nPlease enter your move x and y (0 to 2): ";
    cin >> x >> y;
  }
  else if (player->get_type() == PlayerType::COMPUTER)
  {
    Misere::Misere_AI AI;
    Misere_Board *board = dynamic_cast<Misere_Board *>(player->get_board_ptr());

    char opponent_symbol = (player->get_symbol() == 'X') ? 'O' : 'X';
    Player<char> opponent("Opponent", opponent_symbol, PlayerType::HUMAN);

    AI_move<char> best_move = AI.get_best_move(board, player, &opponent);

    if (best_move.move != nullptr)
    {
      x = best_move.move->get_x();
      y = best_move.move->get_y();
      delete best_move.move;
    }
  }
  return new Move<char>(x, y, player->get_symbol());
}

void Misere_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', ' ');
}