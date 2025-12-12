#include "FourByFour_Board.h"
#include "FourByFour_Move.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>

using namespace std;

/**
 * The constructor initializes a 4x4 board with specific symbols placed at certain positions.
 */
FourByFour_Board::FourByFour_Board() : Board(4, 4)
{
	for (auto &row : board)
	{
		for (auto &cell : row)
		{
			cell = blank_symbol;
		}
	}

	// init state
	board[0][0] = 'O';
	board[0][1] = 'X';
	board[0][2] = 'O';
	board[0][3] = 'X';

	board[3][0] = 'X';
	board[3][1] = 'O';
	board[3][2] = 'X';
	board[3][3] = 'O';
}

/* The `namespace { ... }` block in the code defines an unnamed namespace. Within this unnamed
namespace, the function `is_valid_cell(int x, int y)` is declared. */
namespace
{
	bool is_valid_cell(int x, int y)
	{
		return (x >= 0 && y >= 0 && x < 4 && y < 4);
	}
}

/**
 * The update_board function in C++ updates a 4x4 board with a move if it is valid.
 *
 * @param move The `move` parameter is a pointer to an object of type `Move<char>`, which is then cast
 * to a `FourByFour_Move` object. The `FourByFour_Move` object contains information about a move on a
 * 4x4 board, including the source and destination coordinates,
 *
 * @return The `update_board` function returns a boolean value. It returns `true` if the move was
 * successfully updated on the board according to the specified conditions, and it returns `false` if
 * the move is invalid or cannot be updated on the board.
 */
bool FourByFour_Board::update_board(Move<char> *move)
{
	if (!move)
		return false;
	auto piece_move = static_cast<FourByFour_Move *>(move);

	const int sx = piece_move->get_src_x();
	const int sy = piece_move->get_src_y();
	const int dx = piece_move->get_dst_x();
	const int dy = piece_move->get_dst_y();
	const char mark = piece_move->get_symbol();

	if (!is_valid_cell(sx, sy) || !is_valid_cell(dx, dy) ||
			board[sx][sy] != mark || board[dx][dy] != blank_symbol ||
			abs(dx - sx) + abs(dy - sy) != 1)
	{
		return false;
	}

	board[sx][sy] = blank_symbol;
	board[dx][dy] = mark;

	lst_move = {dx, dy};
	n_moves++;

	return true;
}

/**
 * The function `is_win` checks if a player has won on a 4x4 board by examining the board in different
 * directions for a sequence of at least 3 of the player's symbols.
 *
 * @param player The `player` parameter is a pointer to an object of type `Player<char>`. The `Player`
 * class is a template class that takes a type parameter, in this case, `char`. The `player` object
 * represents a player in the game with a specific symbol (char) assigned to
 *
 * @return The function is checking if the player has won by having at least 3 consecutive symbols in
 * any direction (horizontal, vertical, diagonal). If such a sequence is found, the function returns
 * true indicating that the player has won. Otherwise, it returns false indicating that the player has
 * not won yet.
 */
bool FourByFour_Board::is_win(Player<char> *player)
{
	const char sym = player->get_symbol();
	auto [x, y] = lst_move;

	int directions[4][2] = {
			{1, 0},
			{0, 1},
			{1, 1},
			{1, -1}};

	for (auto &dir : directions)
	{
		int count = 1;

		// Check both ways along this direction (positive and negative)
		for (int sign = -1; sign <= 1; sign += 2)
		{
			for (int step = 1; step < 3; step++)
			{
				int nx = x + dir[0] * step * sign;
				int ny = y + dir[1] * step * sign;

				if (!is_valid_cell(nx, ny) || board[nx][ny] != sym)
					break;

				count++;
			}
		}

		if (count >= 3)
			return true;
	}

	return false;
}

/**
 * The function is_draw() in a C++ class FourByFour_Board always returns false and may potentially
 * check for a draw after 100 moves with no winner.
 *
 * @param player The `player` parameter in the `is_draw` function is a pointer to an object of type
 * `Player<char>`. This object likely represents a player in a game being played on a 4x4 board. The
 * `<char>` template argument indicates that the player is associated with a specific character
 *
 * @return `false` because there is no draw state at all.
 */
bool FourByFour_Board::is_draw(Player<char> *player)
{
	return false; // there's no such a thing as draw state here
								// can possibly add logic for draw after 100 moves if there's no winner.
}

/**
 * The function checks if a player has won on a 4x4 board.
 *
 * @param player Player<char> *player
 *
 * @return The function `game_is_over` is returning the result of the `is_win` function, which checks
 * if the player has won the game on the 4x4 board and no need to check `is_draw` because it returns `false`.
 */
bool FourByFour_Board::game_is_over(Player<char> *player)
{
	return is_win(player); // no need to use is_draw
}
