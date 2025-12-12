#include "Misere_AI.h"
#include <climits> // INT_MAX, INT_MIN
using namespace Misere;

int Misere_AI::minimax(Misere_Board *board, Player<char> *current_player, Player<char> *other_player, bool is_maximizing)
{
  // Base cases
  if (board->is_lose(current_player))
    return is_maximizing ? -10 : 10;

  if (board->is_lose(other_player))
    return is_maximizing ? 10 : -10;

  if (board->is_draw(current_player))
    return 0;

  int best_score = is_maximizing ? INT_MIN : INT_MAX;

  for (int x = 0; x < board->get_rows(); ++x)
  {
    for (int y = 0; y < board->get_columns(); ++y)
    {
      if (board->get_cell(x, y) == ' ')
      {
        Move<char> current_move(x, y, current_player->get_symbol());
        board->update_board(&current_move);

        // Recurse with the other player and min flag
        int score = minimax(board, other_player, current_player, !is_maximizing);

        // Undo move (just for not editing the board while checking for the best move)
        Move<char> undo_move(x, y, 0);
        board->update_board(&undo_move);

        // Update best score
        if (is_maximizing)
          best_score = max(best_score, score);
        else
          best_score = min(best_score, score);
      }
    }
  }

  return best_score;
}

AI_move<char> Misere_AI::get_best_move(Misere_Board *board, Player<char> *ai_player, Player<char> *opponent)
{
  int best_score = INT_MIN; // Because it's doing it for AI only
  AI_move<char> best_move;
  best_move.score = best_score;

  for (int x = 0; x < board->get_rows(); ++x)
  {
    for (int y = 0; y < board->get_columns(); ++y)
    {
      if (board->get_cell(x, y) == ' ')
      {
        // Perform move
        Move<char> current_move(x, y, ai_player->get_symbol());
        board->update_board(&current_move);

        int score = minimax(board, opponent, ai_player, false);

        // Undo move
        Move<char> undo_move(x, y, 0);
        board->update_board(&undo_move);

        if (score > best_score)
        {
          best_score = score;
          best_move.score = score;

          if (best_move.move != nullptr)
            delete best_move.move;

          best_move.move = new Move<char>(x, y, ai_player->get_symbol()); // Don't worry, it's deleted in UI.cpp file
        }
      }
    }
  }

  return best_move;
}