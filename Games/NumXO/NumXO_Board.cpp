

#include "NumXO_Board.h"

NumXO_Board::NumXO_Board() : Board(3, 3)
{
  for (vector<int> &row : board)
    for (int &cell : row)
    {
      cell = blank_symbol;
    }
}

bool NumXO_Board::update_board(Move<int> *move)
{
  int x = move->get_x();
  int y = move->get_y();
  int num = move->get_symbol();

  // auto is_available = [this](int num)
  // { return (num >= 1 && num <= 9 && used_nums.count(num) == 0); };

  if (x < 0 || x >= rows || y < 0 || y >= columns)
    return 0;

  if (board[x][y] != blank_symbol)
    return 0;

  if (!is_num_available(num))
    return 0;

  n_moves++;
  used_nums.insert(num);
  board[x][y] = num;
  return 1;
}

bool NumXO_Board::is_win(Player<int> *player)
{
  auto is_winning_line = [&](int a, int b, int c)
  {
    return ((a + b + c == 15) &&
            (a != blank_symbol && b != blank_symbol && c != blank_symbol));
  };

  // Check rows
  for (int i = 0; i < rows; i++)
    if (is_winning_line(board[i][0], board[i][1], board[i][2]))
      return 1;

  // Check cols
  for (int i = 0; i < columns; i++)
    if (is_winning_line(board[0][i], board[1][i], board[2][i]))
      return 1;

  // Check main diagonal
  if (is_winning_line(board[0][0], board[1][1], board[2][2]))
    return 1;

  // Check off diagonal
  if (is_winning_line(board[0][2], board[1][1], board[2][0]))
    return 1;

  return false;
}

bool NumXO_Board::is_draw(Player<int> *player)
{
  return (!(is_win(player)) && n_moves == 9);
}

bool NumXO_Board::game_is_over(Player<int> *player)
{
  return (is_win(player) || is_draw(player));
}

bool NumXO_Board::is_num_available(int num)
{
  return (num >= 1 && num <= 9 && used_nums.count(num) == 0);
}

si NumXO_Board::get_available_nums(Player<int> *player)
{
  si available;

  // auto is_available = [this](int num)
  // { return (num >= 1 && num <= 9 && used_nums.count(num) == 0); };

  if (player->get_symbol() == 1) // odd player
  {
    for (const int &n : {1, 3, 5, 7, 9})
      if (is_num_available(n))
        available.insert(n);
  }
  else // even player
  {
    for (const int &n : {2, 4, 6, 8})
      if (is_num_available(n))
        available.insert(n);
  }
  return available;
}