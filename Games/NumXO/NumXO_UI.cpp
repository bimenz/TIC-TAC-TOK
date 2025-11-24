
#include <iostream>
#include <iomanip>
#include <cctype>
#include <algorithm> // For std::next
#include "NumXO_UI.h"
#include "NumXO_Board.h"

using namespace std;

NumXO_UI::NumXO_UI() : UI<int>("Welcome to Numerical Tic-Tac-Toe!", 3) {}

Player<int> **NumXO_UI::setup_players() {
  Player<int> **players = new Player<int> *[2];
  vector<string> type_options = {"Human", "Computer"};

  string name1 = get_player_name("Player 1 (Odd)");
  PlayerType type1 = get_player_type_choice("Player 1 (odd)", type_options);
  players[0] = create_player(name1, 1, type1);

  string name2 = get_player_name("Player 2 (Even)");
  PlayerType type2 = get_player_type_choice("Player 2 (Even)", type_options);
  players[1] = create_player(name2, 0, type2);

  return players;
}
Player<int> *NumXO_UI::create_player(string &name, int num, PlayerType type)
{
  // Create player based on type & set of nums
  cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer") << " player: " << name << " (" << (num ? "odd" : "even") << ")\n";

  return new Player<int>(name, num, type);
}

Move<int> *NumXO_UI::get_move(Player<int> *player)
{
  int x, y, num;

  NumXO_Board *board = dynamic_cast<NumXO_Board *>(player->get_board_ptr()); // pointer to the board (to get available nums)

  si available = board->get_available_nums(player);

  if (player->get_type() == PlayerType::HUMAN)
  {

    cout << "Available numbers: { ";
    bool first = true;
    for (const auto &num : available) {
      if (!first) cout << ", ";
      cout << num;
      first = false;
    }
    cout << " }\n";
    cout << "Please enter your move x, y (0 to 2) and a number :\n";

    cin >> x >> y >> num;
  }
  else if (player->get_type() == PlayerType::COMPUTER)
  {
    x = rand() % player->get_board_ptr()->get_rows();
    y = rand() % player->get_board_ptr()->get_columns();
    auto it = next(available.begin(), rand() % available.size()); // moves the iterator by random number from [0, available.size]
    num = *it;
  }
  return new Move<int>(x, y, num);
}