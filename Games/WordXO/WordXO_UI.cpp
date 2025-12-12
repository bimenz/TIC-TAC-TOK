#include <iostream>
#include "WordXO_UI.h"
#include "../../Display.h"

using namespace std;

/**
 * @class WordXO_UI
 * @brief User interface for the WordXO (word-based) Tic-Tac-Toe game variant.
 *
 * WordXO_UI handles all user input and output for the WordXO game.
 * It manages letter input from human players and random letter generation
 * for computer players, with validation against the dictionary.
 *
 * @see WordXO_Board for the game logic
 * @see UI for the base class
 */

/**
 * @brief Constructor for WordXO_UI.
 *
 * Initializes the UI with the game title "Welcome to Word Tic-Tac-Toe!".
 */
WordXO_UI::WordXO_UI() : UI<char>("Welcome to Word Tic-Tac-Toe!", 3) {}

Player<char> **WordXO_UI::setup_players()
{
  auto **players = new Player<char> *[2];
  vector<string> type_options = {"Human", "Computer"};

  string name1 = get_player_name("Player 1");
  PlayerType type1 = get_player_type_choice("Player 1", type_options);
  players[0] = create_player(name1, 1, type1);

  string name2 = get_player_name("Player 2");
  PlayerType type2 = get_player_type_choice("Player 2", type_options);
  players[1] = create_player(name2, 2, type2);

  return players;
}

/**
 * @brief Creates a player of the specified type.
 *
 * Factory method that creates either a human or computer player.
 *
 * @param name Reference to a string containing the player's name.
 * @param symbol The character symbol (typically '1' or '2' for player numbers).
 * @param type The type of player (HUMAN or COMPUTER).
 *
 * @return Pointer to the newly created Player<char> object.
 */
Player<char> *WordXO_UI::create_player(string &name, char symbol, PlayerType type)
{
  cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer") << " player: " << name << " (" << symbol << ")\n";

  return new Player<char>(name, symbol, type);
}

/**
 * @brief Retrieves the next move from a player.
 *
 * Gets the player's next move based on the player type:
 * - For HUMAN players: prompts for input of x and y coordinates (0-2) and a letter (A-Z)
 * - For COMPUTER players: generates random coordinates and random letter
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *
 * @return Pointer to a Move<char> representing the player's move.
 *         The move contains coordinates and the player's letter (A-Z).
 *
 * @see Move for the move class
 * @note Letters are automatically converted to uppercase
 * @note Invalid letters prompt the player to enter again (for human players)
 */
Move<char> *WordXO_UI::get_move(Player<char> *player)
{
  short int x, y;

  char letter;

  if (player->get_type() == PlayerType::HUMAN)
  {
    cout << "\nPlease enter your move x and y (0 to 2) and a letter: ";
    cin >> x >> y;
    cin >> letter;

    if (!isalpha(letter))
    {
      cout << "Invalid input! Please enter a letter (A-Z).\n";
      return get_move(player);
    }

    letter = toupper(letter);
  }
  else if (player->get_type() == PlayerType::COMPUTER)
  {
    x = rand() % player->get_board_ptr()->get_rows();
    y = rand() % player->get_board_ptr()->get_columns();
    letter = 'A' + (rand() % 26);
  }
  return new Move<char>(x, y, letter);
}

void WordXO_UI::display_board_matrix(const vector<vector<char>> &matrix) const
{
  Display::display_word(matrix, ' ');
}