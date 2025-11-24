#include "Pyramid_Board.h"
#include <cctype>

using namespace std;

namespace {

vector<vector<bool>> build_valid_mask() {
    vector<vector<bool>> mask(3, vector<bool>(5, false));

    mask[0][2] = true;

    for (int c = 1; c <= 3; ++c) mask[1][c] = true;

    for (int c = 0; c < 5; ++c) mask[2][c] = true;

    return mask;
}

vector<array<pair<int, int>, 3>> build_winning_lines() {
    return {
        // Vertical / straight
        { pair{0, 2}, pair{1, 2}, pair{2, 2} },

        // Diagonals from the apex
        { pair{0, 2}, pair{1, 1}, pair{2, 0} },
        { pair{0, 2}, pair{1, 3}, pair{2, 4} },

        // Middle-row horizontal
        { pair{1, 1}, pair{1, 2}, pair{1, 3} },

        // Base horizontals
        { pair{2, 0}, pair{2, 1}, pair{2, 2} },
        { pair{2, 1}, pair{2, 2}, pair{2, 3} },
        { pair{2, 2}, pair{2, 3}, pair{2, 4} },
    };
}

} // namespace

Pyramid_Board::Pyramid_Board() : Board(3, 5),
      valid_cells(build_valid_mask()),
      winning_lines(build_winning_lines()) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            board[r][c] = valid_cells[r][c] ? blank_symbol : ' ';
        }
    }
}

bool Pyramid_Board::is_valid_cell(int x, int y) const {
    const bool inside_bounds = !(x < 0 || x >= rows || y < 0 || y >= columns);
    return inside_bounds && valid_cells[x][y];
}

bool Pyramid_Board::update_board(Move<char>* move) {
    const int x = move->get_x();
    const int y = move->get_y();
    const char mark = move->get_symbol();

    if (!is_valid_cell(x, y)) {
        return false;
    }

    if (board[x][y] != blank_symbol && mark != 0) {
        return false;
    }

    if (mark == 0) {
        --n_moves;
        board[x][y] = blank_symbol;

    } else {
        ++n_moves;
        board[x][y] = toupper(mark);
    }

    return true;
}

bool Pyramid_Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();

    for (const auto& line : winning_lines) {
        const auto& a = line[0];
        const auto& b = line[1];
        const auto& c = line[2];

        if (board[a.first][a.second] == sym &&
            board[b.first][b.second] == sym &&
            board[c.first][c.second] == sym) {
            return true;
        }
    }

    return false;
}

bool Pyramid_Board::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_win(player));
}

bool Pyramid_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

