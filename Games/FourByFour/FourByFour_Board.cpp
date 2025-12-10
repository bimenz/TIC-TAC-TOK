#include "FourByFour_Board.h"
#include "FourByFour_Move.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>

using namespace std;

FourByFour_Board::FourByFour_Board() : Board(4, 4) {
	for (auto& row : board) {
		for (auto& cell : row) {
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

namespace {
	bool is_valid_cell(int x, int y) {
		return (x >= 0 && y >= 0 && x < 4 && y < 4);
	}
}

bool FourByFour_Board::update_board(Move<char>* move) {
	if (!move) return false;
	auto piece_move = static_cast<FourByFour_Move*>(move);

	const int sx = piece_move->get_src_x();
	const int sy = piece_move->get_src_y();
	const int dx = piece_move->get_dst_x();
	const int dy = piece_move->get_dst_y();
	const char mark = piece_move->get_symbol();

	if (!is_valid_cell(sx, sy) || !is_valid_cell(dx, dy) ||
	    board[sx][sy] != mark || board[dx][dy] != blank_symbol ||
	    abs(dx - sx) + abs(dy - sy) != 1) {
		return false;
	}

	board[sx][sy] = blank_symbol;
	board[dx][dy] = mark;

	lst_move = {dx, dy};
	n_moves++;

	return true;
}


bool FourByFour_Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();
    auto [x, y] = lst_move;

    int directions[4][2] = {
        {1, 0},
        {0, 1},
        {1, 1},
        {1, -1}
    };

    for (auto& dir : directions) {
        int count = 1;

        // Check both ways along this direction (positive and negative)
        for (int sign = -1; sign <= 1; sign += 2) {
            for (int step = 1; step < 3; step++) {
                int nx = x + dir[0] * step * sign;
                int ny = y + dir[1] * step * sign;

                if (!is_valid_cell(nx, ny) || board[nx][ny] != sym) break;

                count++;
            }
        }

        if (count >= 3) return true;
    }

    return false;
}


bool FourByFour_Board::is_draw(Player<char>* player) {
	return false; // there's no such a thing as draw state here
	// can possibly add logic for draw after 100 moves if there's no winner.
}

bool FourByFour_Board::game_is_over(Player<char>* player) {
	return is_win(player); // no need to use is_draw
}
