

#include "NumXO_Board.h"

/**
 * @class NumXO_Board
 * @brief Game board implementation for Numerical Tic-Tac-Toe variant.
 *
 * NumXO_Board extends the base Board class to implement a number-based Tic-Tac-Toe game
 * where players place numbers 1-9 instead of symbols. Each player has restricted numbers:
 * odd player (1,3,5,7,9) and even player (2,4,6,8). A player wins by getting three
 * numbers that sum to 15 in any row, column, or diagonal.
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for NumXO_Board.
 *
 * Initializes a 3x3 NumXO board with all cells empty.
 * Sets all cells to the blank_symbol (0) to start the game.
 * The move counter (n_moves) is inherited from Board and starts at 0.
 * The used_nums set tracks which numbers have been placed to ensure no duplicates.
 */
NumXO_Board::NumXO_Board() : Board(3, 3)
{
  for (vector<int> &row : board)
    for (int &cell : row)
    {
      cell = blank_symbol;
    }
}

/**
 * @brief Updates the board with a new move.
 *
 * Applies a number placement to the NumXO board. A move is valid only if:
 * - The target cell is empty
 * - Coordinates are within bounds (0-2)
 * - The number has not been used yet (1-9, each number only once)
 *
 * @param move Pointer to a Move<int> object containing:
 *             - x: row coordinate (0-2)
 *             - y: column coordinate (0-2)
 *             - symbol: the number to place (1-9)
 *
 * @return true if the move was successfully applied, false if invalid
 *         (move is out of bounds, cell occupied, or number already used)
 *
 * @see Move for the move class
 * @see is_num_available for number validation
 * @note Each number 1-9 can only be placed once across the entire game
 */
bool NumXO_Board::update_board(Move<int> *move)
{
  const int x = move->get_x();
  const int y = move->get_y();
  const int num = move->get_symbol();

  // auto is_available = [this](int num)
  // { return (num >= 1 && num <= 9 && used_nums.count(num) == 0); };

  if (x < 0 || x >= rows || y < 0 || y >= columns)
    return false;

  if (board[x][y] != blank_symbol)
    return false;

  if (!is_num_available(num))
    return false;

  n_moves++;
  used_nums.insert(num);
  board[x][y] = num;
  return true;
}

/**
 * @brief Checks if the player has won the game.
 *
 * In Numerical Tic-Tac-Toe, a player wins by getting three numbers that sum to 15
 * in any row, column, or diagonal. The numbers can be from any player's available set
 * (odd: 1,3,5,7,9; even: 2,4,6,8).
 *
 * @param player Pointer to the Player<int> whose win condition is being checked.
 *               The player parameter is checked but not used (win is purely number-based).
 *
 * @return true if any row, column, or diagonal sums to 15 with three non-blank numbers,
 *         false otherwise
 *
 * @note The player parameter is not actually used in the check; any valid sum of 15 counts
 * @see is_draw for draw condition
 * @see game_is_over for overall game termination
 */
bool NumXO_Board::is_win(Player<int> *player)
{
  auto is_winning_line = [&](const int a, const int b, const int c)
  {
    return ((a + b + c == 15) &&
            (a != blank_symbol && b != blank_symbol && c != blank_symbol));
  };

  // Check rows
  for (int i = 0; i < rows; i++)
    if (is_winning_line(board[i][0], board[i][1], board[i][2]))
      return true;

  // Check cols
  for (int i = 0; i < columns; i++)
    if (is_winning_line(board[0][i], board[1][i], board[2][i]))
      return true;

  // Check main diagonal
  if (is_winning_line(board[0][0], board[1][1], board[2][2]))
    return true;

  // Check off diagonal
  if (is_winning_line(board[0][2], board[1][1], board[2][0]))
    return true;

  return false;
}

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs when all 9 numbers have been placed (n_moves == 9) and no three-number
 * combination sums to 15.
 *
 * @param player Pointer to the Player<int> whose status is being checked.
 *               Used to verify if a win has occurred.
 *
 * @return true if all moves are made and no winning sum of 15 exists, false otherwise
 *
 * @note Draw is only checked after all moves are made (all numbers 1-9 placed)
 * @see is_win for win condition
 * @see game_is_over for overall game termination
 */
bool NumXO_Board::is_draw(Player<int> *player)
{
  return (!(is_win(player)) && n_moves == 9);
}

/**
 * @brief Checks if the game has ended.
 *
 * The game ends when either:
 * - A winning combination of three numbers summing to 15 is achieved
 * - All 9 numbers have been placed with no winning sum (draw)
 *
 * @param player Pointer to the Player<int> whose game status is being checked.
 *
 * @return true if the game is over (by win or draw), false if game continues
 *
 * @see is_win for win condition (sum of 15)
 * @see is_draw for draw condition
 */
bool NumXO_Board::game_is_over(Player<int> *player)
{
  return (is_win(player) || is_draw(player));
}

bool NumXO_Board::is_num_available(int num) const
{
  return (num >= 1 && num <= 9 && used_nums.count(num) == 0);
}

si NumXO_Board::get_available_nums(const Player<int> *player) const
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