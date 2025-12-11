#include "Pyramid_Board.h"
#include <cctype>

using namespace std;

namespace
{

    vector<vector<bool>> build_valid_mask()
    {
        vector<vector<bool>> mask(3, vector<bool>(5, false));

        mask[0][2] = true;

        for (int c = 1; c <= 3; ++c)
            mask[1][c] = true;

        for (int c = 0; c < 5; ++c)
            mask[2][c] = true;

        return mask;
    }

    vector<array<pair<int, int>, 3>> build_winning_lines()
    {
        return {
            // Vertical / straight
            {pair{0, 2}, pair{1, 2}, pair{2, 2}},

            // Diagonals from the apex
            {pair{0, 2}, pair{1, 1}, pair{2, 0}},
            {pair{0, 2}, pair{1, 3}, pair{2, 4}},

            // Middle-row horizontal
            {pair{1, 1}, pair{1, 2}, pair{1, 3}},

            // Base horizontals
            {pair{2, 0}, pair{2, 1}, pair{2, 2}},
            {pair{2, 1}, pair{2, 2}, pair{2, 3}},
            {pair{2, 2}, pair{2, 3}, pair{2, 4}},
        };
    }

} // namespace

/**
 * @class Pyramid_Board
 * @brief Game board implementation for Pyramid Tic-Tac-Toe variant.
 *
 * Pyramid_Board extends the base Board class to implement Tic-Tac-Toe on a pyramid-shaped
 * board. The board is 3 rows x 5 columns with a special pyramid mask that restricts valid
 * cell placement. Row 0 has 1 cell (apex), Row 1 has 3 cells (middle), Row 2 has 5 cells (base).
 * A player wins by getting three consecutive symbols in any of the 7 defined winning lines.
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for Pyramid_Board.
 *
 * Initializes a 3x5 Pyramid board with a pyramid-shaped valid cell mask.
 * Only cells within the pyramid shape are playable; other cells display spaces.
 * The valid_cells mask and winning_lines are built once during initialization.
 * The move counter (n_moves) is inherited from Board and starts at 0.
 */
Pyramid_Board::Pyramid_Board() : Board(3, 5),
                                 valid_cells(build_valid_mask()),
                                 winning_lines(build_winning_lines())
{
    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            board[r][c] = valid_cells[r][c] ? blank_symbol : ' ';
        }
    }
}

/**
 * @brief Checks if a cell position is valid within the pyramid shape.
 *
 * @param x Row coordinate
 * @param y Column coordinate
 *
 * @return true if the cell is within bounds and inside the pyramid shape mask,
 *         false otherwise
 */
bool Pyramid_Board::is_valid_cell(int x, int y) const
{
    const bool inside_bounds = !(x < 0 || x >= rows || y < 0 || y >= columns);
    return inside_bounds && valid_cells[x][y];
}

/**
 * @brief Updates the board with a new move or undoes a move.
 *
 * Applies a move to the Pyramid board. A move is valid only if the target cell
 * is within the pyramid shape and empty.
 *
 * Rules:
 * - A move can be placed on an empty valid cell (blank_symbol) or as an undo (mark == 0)
 * - When mark == 0, the move at (x, y) is undone and the cell is cleared
 * - When a normal move is made, the mark is placed on the board (converted to uppercase)
 *
 * @param move Pointer to a Move<char> object containing:
 *             - x: row coordinate (0-2)
 *             - y: column coordinate (0-4)
 *             - symbol: the player's mark ('X' or 'O'), or 0 to undo
 *
 * @return true if the move was successfully applied or undone, false if invalid
 *         (move is out of bounds, outside pyramid shape, or cell occupied)
 *
 * @see Move for the move class
 * @see is_valid_cell for pyramid shape validation
 */
bool Pyramid_Board::update_board(Move<char> *move)
{
    const int x = move->get_x();
    const int y = move->get_y();
    const char mark = move->get_symbol();

    if (!is_valid_cell(x, y))
    {
        return false;
    }

    if (board[x][y] != blank_symbol && mark != 0)
    {
        return false;
    }

    if (mark == 0)
    {
        --n_moves;
        board[x][y] = blank_symbol;
    }
    else
    {
        ++n_moves;
        board[x][y] = toupper(mark);
    }

    return true;
}

/**
 * @brief Checks if the player has won the game.
 *
 * In Pyramid Tic-Tac-Toe, a player wins by getting three consecutive symbols
 * in any of the 7 predefined winning lines (vertical, diagonals, horizontals).
 *
 * @param player Pointer to the Player<char> whose win condition is being checked.
 *               The player's symbol determines which marks to look for.
 *
 * @return true if the player has three consecutive symbols in any winning line,
 *         false otherwise
 *
 * @see is_draw for draw condition
 * @see game_is_over for overall game termination
 */
bool Pyramid_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();

    for (const auto &line : winning_lines)
    {
        const auto &a = line[0];
        const auto &b = line[1];
        const auto &c = line[2];

        if (board[a.first][a.second] == sym &&
            board[b.first][b.second] == sym &&
            board[c.first][c.second] == sym)
        {
            return true;
        }
    }

    return false;
}

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs when all 9 valid cells are filled (n_moves == 9) and neither
 * player has achieved three in a row.
 *
 * @param player Pointer to the Player<char> whose status is being checked.
 *               Used to verify if the player has won.
 *
 * @return true if all valid cells are filled and no player has won, false otherwise
 *
 * @note Draw is only checked after all moves are made (n_moves == 9)
 * @see is_win for win condition
 * @see game_is_over for overall game termination
 */
bool Pyramid_Board::is_draw(Player<char> *player)
{
    return (n_moves == 9 && !is_win(player));
}

/**
 * @brief Checks if the game has ended.
 *
 * The game ends when either:
 * - A player achieves three in a row (wins)
 * - All valid cells are filled with no winner (draw)
 *
 * @param player Pointer to the Player<char> whose game status is being checked.
 *
 * @return true if the game is over (by win or draw), false if game continues
 *
 * @see is_win for win condition
 * @see is_draw for draw condition
 */
bool Pyramid_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}
