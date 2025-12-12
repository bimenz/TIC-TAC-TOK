
#include <iostream>
#include <iomanip>
#include "Misere_UI.h"
#include "Misere_AI.h"
#include "../../Display.h"


Misere_UI::Misere_UI() : UI<char>("Welcome to Misere Tic-Tac-Toe!", 3)
{
}

Player<char> *Misere_UI::create_player(string &name, char symbol, PlayerType type)
{
  // Create player based on type
  cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
       << " player: " << name << " (" << symbol << ")\n";

  return new Player<char>(name, symbol, type);
}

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
    Misere_AI AI;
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