#include "WordXO_Board.h"
#include <fstream>
#include <unordered_set>
#include <iostream>

WordXO_Board::WordXO_Board() : Board(3, 3)
{
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      board[i][j] = blank_symbol;
}

bool WordXO_Board::update_board(Move<char> *move)
{
  int x = move->get_x();
  int y = move->get_y();
  char letter = move->get_symbol();

  if (x < 0 || x >= rows || y < 0 || y >= columns)
    return false;

  if (board[x][y] != blank_symbol)
    return false;

  if (letter < 'A' || letter > 'Z')
    return false;

  n_moves++;
  board[x][y] = letter;
  return true;
}

bool WordXO_Board::is_win(Player<char> *player)
{
  auto is_in_dic = [](char a, char b, char c)
  {
    static unordered_set<string> dict = []()
    {
      unordered_set<string> words;
      ifstream file("../dic.txt");
      
      string word;
      while (file >> word)
        words.insert(word);

      return words;
    }();

    if (a == ' ' || b == ' ' || c == ' ')
      return false;

    string word{a, b, c};
    string rev_word{c, b, a};
    return dict.count(word) || dict.count(rev_word);
  };

  // Check rows
  for (int i = 0; i < rows; ++i)
    if (is_in_dic(board[i][0], board[i][1], board[i][2]))
      return true;

  // Check cols
  for (int i = 0; i < columns; ++i)
    if (is_in_dic(board[0][i], board[1][i], board[2][i]))
      return true;

  // Check main diagonal
  if (is_in_dic(board[0][0], board[1][1], board[2][2]))
    return true;

  // Check off diagonal
  if (is_in_dic(board[0][2], board[1][1], board[2][0]))
    return true;

  return false;
}

bool WordXO_Board::is_draw(Player<char> *player)
{
  return (n_moves == 9 && !is_win(player));
}

bool WordXO_Board::game_is_over(Player<char> *player)
{
  return (is_win(player) || is_draw(player));
}