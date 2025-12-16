#include <iostream>
#include <iomanip>
#include <cctype>
#include "Ultimate_Board.h"

using namespace std;

/**
 * @class Ultimate_Board
 * @brief Game board implementation for Ultimate Tic-Tac-Toe meta-game variant.
 *
 * Ultimate_Board extends the base Board class to implement Ultimate Tic-Tac-Toe,
 * a meta-game with a 9x9 board divided into nine 3x3 sub-boards (the "mega-board").
 * Players must win individual 3x3 sub-boards to place marks on the corresponding position
 * in the mega-board. The opponent's move determines which sub-board the next player must play in.
 * A player wins by getting three sub-boards in a row on the mega-board.
 *
 * @see Board for the base class
 * @see Move for move representation
 */

/**
 * @brief Constructor for Ultimate_Board.
 *
 * Initializes a 9x9 Ultimate board with all cells empty.
 * Sets all cells to the blank_symbol (' ') to start the game.
 * The move counter (n_moves) is inherited from Board and starts at 0.
 * The mega_board tracks sub-board wins.
 */
Ultimate_Board::Ultimate_Board() : Board(9, 9)
{
    // Initialize all cells with blank_symbol
    for (auto &row : board)
        for (auto &cell : row)
            cell = blank_symbol;
}

/**
 * @brief Updates the board with a new move or undoes a move.
 *
 * Applies a move to the Ultimate board. A move is valid only if the target cell
 * is empty and within the playable region determined by the opponent's last move.
 *
 * Rules:
 * - A move can be placed on an empty valid cell (blank_symbol) or as an undo (mark == 0)
 * - When mark == 0, the move at (x, y) is undone and the cell is cleared
 * - When a normal move is made, the mark is placed on the board (converted to uppercase)
 * - If the previous move ends in a sub-board, that sub-board becomes the play region
 * - Otherwise, all playable cells are available (excluding completed sub-boards)
 * - Cells marked with can_not_play_symbol are restricted based on region-locking rules
 *
 * @param move Pointer to a Move<char> object containing:
 *             - x: row coordinate (0-8)
 *             - y: column coordinate (0-8)
 *             - symbol: the player's mark ('X' or 'O'), or 0 to undo
 *
 * @return true if the move was successfully applied or undone, false if invalid
 *         (move is out of bounds, outside playable region, or cell occupied)
 *
 * @see Move for the move class
 * @note Region-locking updates all playable cells after each move
 */
bool Ultimate_Board::update_board(Move<char> *move)
{
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    // Validate move and apply if valid
    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (board[x][y] == blank_symbol || mark == 0))
    {
        if (mark == 0)
        {
            // Undo move
            n_moves--;
            board[x][y] = blank_symbol;
        }
        else
        {
            // Apply move
            n_moves++;
            m_moves[x / 3][y / 3]++;
            board[x][y] = toupper(mark);
            last_move = {x, y};

            // A function to check for the three consecutive symbols
            auto all_equal = [&](char a, char b, char c)
            {
                return a == b && b == c && a != blank_symbol;
            };

            // Get the position of the top left corner of the small board where the last move made
            pair<int, int> small_board_top_left_pos = {(last_move.first / 3) * 3, (last_move.second / 3) * 3};
            auto [r, c] = small_board_top_left_pos;

            // ===================== Check small board start =====================

            // Check rows and columns of the small board where the player made his move on (3 x 3)
            for (int i = 0; i < 3; i++)
            {
                if ((all_equal(board[r + i][c + 0], board[r + i][c + 1], board[r + i][c + 2]) && board[r + i][c + 0] == mark) ||
                    (all_equal(board[r + 0][c + i], board[r + 1][c + i], board[r + 2][c + i]) && board[r + 0][c + i] == mark))
                {
                    mega_board[r / 3][c / 3] = mark;
                    n_moves += 9 - m_moves[r / 3][c / 3];
                    m_moves[r / 3][c / 3] = 9;
                }
            }

            // Check diagonals of the small board where the player made his move on (3 x 3)
            if ((all_equal(board[r + 0][c + 0], board[r + 1][c + 1], board[r + 2][c + 2]) && board[r + 1][c + 1] == mark) ||
                (all_equal(board[r + 0][c + 2], board[r + 1][c + 1], board[r + 2][c + 0]) && board[r + 1][c + 1] == mark))
            {
                mega_board[r / 3][c / 3] = mark;
                n_moves += 9 - m_moves[r / 3][c / 3];
                m_moves[r / 3][c / 3] = 9;
            }

            // ===================== Check small board end =====================

            if (m_moves[x % 3][y % 3] < 9)
            {
                for (int i = 0; i < rows; i++)
                {
                    for (int j = 0; j < columns; j++)
                    {
                        if (i >= x % 3 * 3 && i <= x % 3 * 3 + 2 && j >= y % 3 * 3 && j <= y % 3 * 3 + 2)
                        {
                            if (board[i][j] == can_not_play_symbol)
                            {
                                board[i][j] = blank_symbol;
                            }
                        }
                        else
                        {
                            if (board[i][j] == blank_symbol)
                            {
                                board[i][j] = can_not_play_symbol;
                            }
                        }
                    }
                }
            }
            else
            {
                for (int i = 0; i < rows; i++)
                {
                    for (int j = 0; j < columns; j++)
                    {
                        if (m_moves[i / 3][j / 3] < 9)
                        {
                            if (board[i][j] == can_not_play_symbol)
                            {
                                board[i][j] = blank_symbol;
                            }
                        }
                        else
                        {
                            if (board[i][j] == blank_symbol)
                            {
                                board[i][j] = can_not_play_symbol;
                            }
                        }
                    }
                }
            }
        }
        return true;
    }
    return false;
}

/**
 * @brief Checks if the player has won the game.
 *
 * In Ultimate Tic-Tac-Toe, a player wins by getting three sub-board wins
 * in a row on the mega-board. This function also updates the mega-board
 * based on wins in individual 3x3 sub-boards where the last move was made.
 *
 * Algorithm:
 * 1. First checks if the last move won its sub-board, marks it on mega-board
 * 2. Then checks if the player has three in a row on the mega-board
 * 3. Checks both rows/columns and diagonals of the 3x3 mega-board
 *
 * @param player Pointer to the Player<char> whose win condition is being checked.
 *
 * @return true if the player has three sub-board wins in a row on the mega-board,
 *         false otherwise
 *
 * @see is_draw for draw condition
 * @see game_is_over for overall game termination
 * @note Mega-board tracks which sub-boards each player has won
 */
bool Ultimate_Board::is_win(Player<char> *player)
{
    const char sym = player->get_symbol();

    // A function to check for the three consecutive symbol
    auto all_equal = [&](char a, char b, char c)
    {
        return a == b && b == c && a != blank_symbol;
    };

    // // Get the position of the top left corner of the small board where the last move made
    // pair<int, int> small_board_top_left_pos = {(last_move.first / 3) * 3, (last_move.second / 3) * 3};
    // auto [r, c] = small_board_top_left_pos;

    // // ===================== Check small board start =====================

    // // Check rows and columns of the small board where the player made his move on (3 x 3)
    // for (int i = 0; i < 3; i++)
    // {
    //     if ((all_equal(board[r + i][c + 0], board[r + i][c + 1], board[r + i][c + 2]) && board[r + i][c + 0] == sym) ||
    //         (all_equal(board[r + 0][c + i], board[r + 1][c + i], board[r + 2][c + i]) && board[r + 0][c + i] == sym))
    //     {
    //         mega_board[r / 3][c / 3] = sym;
    //         n_moves += 9 - m_moves[r / 3][c / 3];
    //         m_moves[r / 3][c / 3] = 9;
    //     }
    // }

    // // Check diagonals of the small board where the player made his move on (3 x 3)
    // if ((all_equal(board[r + 0][c + 0], board[r + 1][c + 1], board[r + 2][c + 2]) && board[r + 1][c + 1] == sym) ||
    //     (all_equal(board[r + 0][c + 2], board[r + 1][c + 1], board[r + 2][c + 0]) && board[r + 1][c + 1] == sym))
    // {
    //     mega_board[r / 3][c / 3] = sym;
    //     n_moves += 9 - m_moves[r / 3][c / 3];
    //     m_moves[r / 3][c / 3] = 9;
    // }

    // // ===================== Check small board end =====================

    // ===================== Check mega board start =====================

    // Check rows and columns of the mega board (9 x 9)
    for (int i = 0; i < 3; i++)
    {
        if ((all_equal(mega_board[i][0], mega_board[i][1], mega_board[i][2]) && mega_board[i][0] == sym) ||
            (all_equal(mega_board[0][i], mega_board[1][i], mega_board[2][i]) && mega_board[0][i] == sym))
            return true;
    }

    // Check diagonals of the mega board (9 x 9)
    if ((all_equal(mega_board[0][0], mega_board[1][1], mega_board[2][2]) && mega_board[1][1] == sym) ||
        (all_equal(mega_board[0][2], mega_board[1][1], mega_board[2][0]) && mega_board[1][1] == sym))
        return true;

    // ===================== Check mega board end =====================

    return false;
}

/**
 * @brief Checks if the game is a draw.
 *
 * A draw occurs when all 81 cells are filled (n_moves == 81) and neither
 * player has achieved three in a row on the mega-board.
 *
 * @param player Pointer to the Player<char> whose status is being checked.
 *               Used to verify if the player has won.
 *
 * @return true if all cells are filled and no player has won, false otherwise
 *
 * @see is_win for win condition
 * @see game_is_over for overall game termination
 */
bool Ultimate_Board::is_draw(Player<char> *player)
{
    return ((n_moves == 81 && !is_win(player)));
}

/**
 * @brief Checks if the game has ended.
 *
 * The game ends when either:
 * - A player achieves three sub-board wins in a row on the mega-board (wins)
 * - All 81 cells are filled with no winner on the mega-board (draw)
 *
 * @param player Pointer to the Player<char> whose game status is being checked.
 *
 * @return true if the game is over (by win or draw), false if game continues
 *
 * @see is_win for win condition
 * @see is_draw for draw condition
 */
bool Ultimate_Board::game_is_over(Player<char> *player)
{
    return is_win(player) || is_draw(player);
}