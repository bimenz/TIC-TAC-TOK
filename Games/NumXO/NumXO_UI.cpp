
#include <iostream>
#include <iomanip>
#include <cctype>
#include <algorithm> // For std::next
#include "NumXO_UI.h"
#include "NumXO_Board.h"
#include "../../Display.h"

using namespace std;

/**
 * @class NumXO_UI
 * @brief User interface for the Numerical Tic-Tac-Toe game variant.
 *
 * NumXO_UI handles all user input and output for the Numerical Tic-Tac-Toe game.
 * It manages player interaction for both human and computer players.
 * Players alternate placing numbers 1-9 with restricted sets (odd/even).
 * The game displays available numbers and handles special player setup (Odd/Even assignment).
 *
 * @see NumXO_Board for the game logic
 * @see UI for the base class
 */

/**
 * @brief Constructor for NumXO_UI.
 *
 * Initializes the UI with a welcome message and sets the cell display width to 3.
 */
NumXO_UI::NumXO_UI() : UI<int>("Welcome to Numerical Tic-Tac-Toe!", 3) {}

Player<int> **NumXO_UI::setup_players()
{
  auto **players = new Player<int> *[2];
  vector<string> type_options = {"Human", "Computer"};

  string name1 = get_player_name("Player 1 (Odd)");
  PlayerType type1 = get_player_type_choice("Player 1 (odd)", type_options);
  players[0] = create_player(name1, 1, type1);

  string name2 = get_player_name("Player 2 (Even)");
  PlayerType type2 = get_player_type_choice("Player 2 (Even)", type_options);
  players[1] = create_player(name2, 2, type2);

  return players;
}
/**
 * @brief Creates a player of the specified type and number category.
 *
 * Factory method that creates either a human or computer player.
 * The num parameter determines the player's number category:
 * - Odd number: player can use numbers 1, 3, 5, 7, 9
 * - Even number: player can use numbers 2, 4, 6, 8
 *
 * @param name Reference to a string containing the player's name.
 * @param num The category identifier (1 for Odd, 2 for Even).
 * @param type The type of player to create (HUMAN or COMPUTER).
 *
 * @return Pointer to the newly created Player<int> object.
 *         The caller is responsible for freeing this memory.
 *
 * @see PlayerType for available player types
 * @see Player for the player class
 */
Player<int> *NumXO_UI::create_player(string &name, const int num, const PlayerType type)
{
  // Create player based on type & set of nums
  cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer") << " player: " << name << " (" << (num % 2 == 1 ? "odd" : "even") << ")\n";

  return new Player<int>(name, num, type);
}

/**
 * @brief Retrieves the next move from a player.
 *
 * Gets the player's next move based on the player type:
 * - For HUMAN players: prompts for input of x, y coordinates and a valid number
 * - For COMPUTER players: generates random coordinates and selects random available number
 *
 * The available numbers depend on the player's category (odd or even).
 * Human players are shown available numbers before input; invalid numbers trigger re-prompt.
 *
 * @param player Pointer to the current Player<int> whose turn it is.
 *               Cannot be nullptr.
 *
 * @return Pointer to a Move<int> object representing the player's move.
 *         The move contains the x-coordinate, y-coordinate, and the number to place.
 *         The caller is responsible for freeing this memory.
 *
 * @note For human players, input validation ensures only available numbers are accepted
 * @note For computer players, selection is random among available numbers
 * @note Available numbers are restricted by player category (odd: 1,3,5,7,9; even: 2,4,6,8)
 *
 * @see Move for the move class
 * @see PlayerType to check player type
 */
Move<int> *NumXO_UI::get_move(Player<int> *player)
{
  int x, y, num;

  const auto *board = dynamic_cast<NumXO_Board *>(player->get_board_ptr()); // Pointer to the board (to get available nums)

  si available = board->get_available_nums(player);

  if (player->get_type() == PlayerType::HUMAN)
  {

    print_available_nums(available);

    cout << "Please enter your move x, y (0 to 2) and a number:\n";

    cin >> x >> y >> num;

    // Check number input
    if (available.find(num) == available.end())
    {
      cout << "Invalid number! \n";

      return get_move(player);
    }
  }
  else if (player->get_type() == PlayerType::COMPUTER)
  {
    x = rand() % player->get_board_ptr()->get_rows();
    y = rand() % player->get_board_ptr()->get_columns();
    const auto it = next(available.begin(), rand() % available.size()); // Moves the iterator by random number from [0, available.size]
    num = *it;
  }
  return new Move<int>(x, y, num);
}
void NumXO_UI::print_available_nums(si s)
{
  cout << "Available numbers: { ";
  bool first = true;
  for (const auto &num : s)
  {
    if (!first)
      cout << ", ";
    cout << num;
    first = false;
  }
  cout << " }\n";
}

void NumXO_UI::display_board_matrix(const vector<vector<int>> &matrix) const
{
  Display::display_numerical(matrix, 0);
}