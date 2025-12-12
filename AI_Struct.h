#pragma once
#include "BoardGame_Classes.h"

template <class T>
struct AI_move
{
  Move<T> *move;
  int score;

  AI_move() : move(nullptr), score(0) {}
  AI_move(int Score) : score(Score), move(nullptr) {}
  AI_move(int Score, Move<T> *Move) : score(Score), move(Move) {}
};