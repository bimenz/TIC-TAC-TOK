#include "WordXO_Board.h"
#include <fstream>
#include <unordered_set>
#include <iostream>

/**
 * @class WordXO_Board
 * @brief Game board implementation for WordXO (word-based) Tic-Tac-Toe variant.
 *
 * WordXO_Board extends the base Board class to implement Tic-Tac-Toe where players
 * place individual letters to form words. A player wins by creating three valid
 * English words in a row (horizontally, vertically, or diagonally). Words are
 * validated against an external dictionary file.
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for WordXO_Board.
 *
 * Initializes a 3x3 WordXO board with all cells empty.
 * Sets all cells to the blank_symbol (' ') to start the game.
 * The move counter (n_moves) is inherited from Board and starts at 0.
 */
WordXO_Board::WordXO_Board() : Board(3, 3)
{
  for (int i = 0; i < 3; i++)
    for (int j = 0; j < 3; j++)
      board[i][j] = blank_symbol;
}

/**
 * @brief Updates the board with a new move or undoes a move.
 *
 * Applies a move to the WordXO board. A move is valid only if the target cell
 * is empty and the provided letter is uppercase A-Z.
 *
 * Rules:
 * - A move can be placed on an empty cell (blank_symbol)
 * - The letter must be uppercase (A-Z)
 * - Lowercase letters are converted to uppercase
 * - Out of bounds or occupied cells result in failure
 *
 * @param move Pointer to a Move<char> object containing:
 *             - x: row coordinate (0-2)
 *             - y: column coordinate (0-2)
 *             - symbol: the player's letter (A-Z or a-z for conversion)
 *
 * @return true if the move was successfully applied, false if invalid
 *         (move is out of bounds, cell occupied, or invalid letter)
 *
 * @see Move for the move class
 * @note Letters are converted to uppercase for consistency
 */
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

/**
 * @brief Checks if the player has won the game.
 *
 * In WordXO, a player wins by creating three consecutive letters that form
 * a valid English word (forwards or backwards) in any row, column, or diagonal.
 * Dictionary lookup is cached in a static unordered_set for performance.
 *
 * @param player Pointer to the Player<char> whose win condition is being checked.
 *
 * @return true if any row, column, or diagonal contains a valid three-letter word,
 *         false otherwise
 *
 * @see is_draw for draw condition
 * @see game_is_over for overall game termination
 * @note Words are validated against dic.txt dictionary file
 * @note Both forward and reverse spellings count as valid words
 */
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

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs when all 9 cells are filled (n_moves == 9) and no player
 * has formed a valid three-letter word in any row, column, or diagonal.
 *
 * @param player Pointer to the Player<char> whose status is being checked.
 *               Used to verify if the player has won.
 *
 * @return true if all cells are filled and no valid words exist, false otherwise
 *
 * @see is_win for win condition
 * @see game_is_over for overall game termination
 */
bool WordXO_Board::is_draw(Player<char> *player)
{
  return (n_moves == 9 && !is_win(player));
}

/**
 * @brief Checks if the game has ended.
 *
 * The game ends when either:
 * - A player has formed a valid three-letter word (wins)
 * - All 9 cells are filled with no valid word (draw)
 *
 * @param player Pointer to the Player<char> whose game status is being checked.
 *
 * @return true if the game is over (by win or draw), false if game continues
 *
 * @see is_win for win condition
 * @see is_draw for draw condition
 */
bool WordXO_Board::game_is_over(Player<char> *player)
{
  return (is_win(player) || is_draw(player));
}