virtual void display_board_matrix(const vector<vector<char>> &matrix) const;
void FourByFour_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', '.');
}
#include "../../Display.h"
