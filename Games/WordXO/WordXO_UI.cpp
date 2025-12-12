#include <iostream>
#include "WordXO_UI.h"
#include "../../Display.h"

using namespace std;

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

Player<char> *WordXO_UI::create_player(string &name, char symbol, PlayerType type)
{
  cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer") << " player: " << name << " (" << symbol << ")\n";

  return new Player<char>(name, symbol, type);
}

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