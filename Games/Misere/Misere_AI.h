

#pragma once

#include "Misere.h"
template <class any_type>
struct AI_move
{
  AI_move() : move(nullptr), score(0) {}
  AI_move(int Score) : score(Score) {}
  AI_move(int Score, Move<char> *Move) : score(Score), move(Move) {}

  Move<char> *move;
  int score;
};
class Misere_AI
{

  // That function uses (is_maximizing) a flag instead of depending on player type (which isn't correct)
  int minimax(Misere_Board *board, Player<char> *current_player, Player<char> *other_player, bool is_maximizing);

public:
  AI_move<char> get_best_move(Misere_Board *board, Player<char> *player, Player<char> *opponent);
};