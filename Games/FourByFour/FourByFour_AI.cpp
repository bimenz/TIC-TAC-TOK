#include "FourByFour_AI.h"
#include <algorithm>

const int FourByFour_AI::INF = 1000000;
const int FourByFour_AI::DX[4] = {-1, 1, 0, 0};
const int FourByFour_AI::DY[4] = {0, 0, -1, 1};
/**
 * The function "in_bounds" checks if a given coordinate (x, y) is within the bounds of a 4x4 grid.
 *
 * @param x The parameter `x` represents the x-coordinate of a cell in a 4x4 grid. The `in_bounds`
 * function is used to check if the given x and y coordinates are within the bounds of the 4x4 grid.
 * @param y The `y` parameter in the `in_bounds` function represents the vertical position in a 4x4
 * grid. It is used to check if a given coordinate is within the bounds of the grid.
 *
 * @return The function `in_bounds` returns a boolean value, which is `true` if the given coordinates
 * `(x, y)` are within the bounds of a 4x4 grid (i.e., if `x` and `y` are both greater than or equal to
 * 0 and less than 4), and `false` otherwise.
 */
bool FourByFour_AI::in_bounds(int x, int y)
{
    return x >= 0 && x < 4 && y >= 0 && y < 4;
}

/**
 * The function generates possible moves for a given symbol on a 4x4 board based on the current board
 * state.
 *
 * @param board The `board` parameter is of type `FourByFour_Board`, which represents the game board
 * for a 4x4 game. It contains information about the current state of the game board, such as the
 * positions of symbols on the board.
 * @param symbol The `symbol` parameter in the `generate_moves` function represents the player's symbol
 * on the game board. It is used to identify the player's pieces on the board so that valid moves can
 * be generated based on the current board state.
 *
 * @return The function `generate_moves` returns a vector of `FourByFour_Move` objects, which are
 * generated based on the input `FourByFour_Board` and symbol provided.
 */
std::vector<FourByFour_Move> FourByFour_AI::generate_moves(
    const FourByFour_Board &board,
    char symbol)
{
    std::vector<FourByFour_Move> moves;
    auto grid = board.get_board_matrix();

    for (int x = 0; x < 4; ++x)
    {
        for (int y = 0; y < 4; ++y)
        {
            if (grid[x][y] != symbol)
                continue;

            for (int d = 0; d < 4; ++d)
            {
                int nx = x + DX[d];
                int ny = y + DY[d];

                if (in_bounds(nx, ny) && grid[nx][ny] == '.')
                {
                    moves.emplace_back(x, y, nx, ny, symbol);
                }
            }
        }
    }

    return moves;
}

/**
 * The function counts the number of possible moves for a given symbol on a FourByFour board.
 *
 * @param board The `board` parameter represents the current state of the game board in the FourByFour
 * game. It contains information about the positions of the symbols on the board.
 * @param symbol Symbol is the player's symbol (either 'X' or 'O') for whom you want to count the
 * mobility on the board.
 *
 * @return The function `count_mobility` is returning the number of possible moves that can be made by
 * the player with the given symbol on the provided board.
 */
int FourByFour_AI::count_mobility(const FourByFour_Board &board, char symbol)
{
    return static_cast<int>(generate_moves(board, symbol).size());
}

/**
 * This function counts the occurrences of a specific symbol in the center squares of a 4x4 board.
 *
 * @param board The `board` parameter is an object of the `FourByFour_Board` class, which represents
 * the game board for a 4x4 game. The `get_board_matrix()` method of the `FourByFour_Board` class
 * returns a 2D matrix representing the current state of
 * @param symbol The `symbol` parameter represents the player's symbol (either 'X' or 'O') for which
 * you want to count the number of occurrences in the center squares of the board. The function
 * `count_center_control` takes a `FourByFour_Board` object and the player's symbol as
 *
 * @return The function `count_center_control` returns the count of how many times the symbol appears
 * in the center squares of the board, specifically at positions (1,1), (1,2), (2,1), and (2,2).
 */
int FourByFour_AI::count_center_control(const FourByFour_Board &board, char symbol)
{
    auto grid = board.get_board_matrix();
    int count = 0;

    // Center squares: (1,1), (1,2), (2,1), (2,2)
    if (grid[1][1] == symbol)
        ++count;
    if (grid[1][2] == symbol)
        ++count;
    if (grid[2][1] == symbol)
        ++count;
    if (grid[2][2] == symbol)
        ++count;

    return count;
}

/**
 * The function `count_threats` in the `FourByFour_AI` class calculates the number of potential threats
 * (lines of 3 with 2 symbols and 1 empty space) for a given symbol on a 4x4 board.
 *
 * @param board The `FourByFour_AI::count_threats` function you provided is used to count potential
 * threats in a 4x4 board for a given symbol. The function iterates through all possible lines of 3 in
 * horizontal, vertical, diagonal, and anti-diagonal directions to check for threats
 * @param symbol The `symbol` parameter in the `count_threats` function represents the player's symbol
 * (either 'X' or 'O') for which you want to count the threats on the board. The function analyzes the
 * board to find potential threats where the player could win by placing one more symbol in
 *
 * @return The function `count_threats` in the provided code snippet returns the total number of
 * potential threats (lines of 3 with 2 symbols of the given `symbol` and 1 empty space) on the
 * FourByFour board represented by the `board` parameter.
 */
int FourByFour_AI::count_threats(const FourByFour_Board &board, char symbol)
{
    auto grid = board.get_board_matrix();
    int threats = 0;

    // Check all possible lines of 3
    // Horizontal lines
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col <= 1; ++col)
        {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k)
            {
                char c = grid[row][col + k];
                if (c == symbol)
                    ++sym_count;
                else if (c == '.')
                    ++empty_count;
            }

            // Two of ours + one empty = threat
            if (sym_count == 2 && empty_count == 1)
                ++threats;
        }
    }

    // Vertical lines
    for (int col = 0; col < 4; ++col)
    {
        for (int row = 0; row <= 1; ++row)
        {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k)
            {
                char c = grid[row + k][col];
                if (c == symbol)
                    ++sym_count;
                else if (c == '.')
                    ++empty_count;
            }

            if (sym_count == 2 && empty_count == 1)
                ++threats;
        }
    }

    // Diagonal lines (top-left to bottom-right)
    for (int row = 0; row <= 1; ++row)
    {
        for (int col = 0; col <= 1; ++col)
        {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k)
            {
                char c = grid[row + k][col + k];
                if (c == symbol)
                    ++sym_count;
                else if (c == '.')
                    ++empty_count;
            }

            if (sym_count == 2 && empty_count == 1)
                ++threats;
        }
    }

    // Anti-diagonal lines (top-right to bottom-left)
    for (int row = 0; row <= 1; ++row)
    {
        for (int col = 2; col < 4; ++col)
        {
            int sym_count = 0;
            int empty_count = 0;

            for (int k = 0; k < 3; ++k)
            {
                char c = grid[row + k][col - k];
                if (c == symbol)
                    ++sym_count;
                else if (c == '.')
                    ++empty_count;
            }

            if (sym_count == 2 && empty_count == 1)
                ++threats;
        }
    }

    return threats;
}

/**
 * The function checks if a player has an immediate win in a FourByFour game board.
 *
 * @param board The `board` parameter represents the current state of the game board in a FourByFour
 * game. It contains information about the positions of the players' symbols on the board.
 * @param player The `player` parameter is a pointer to an object of type `Player<char>`, which
 * represents a player in the game. The `Player` class is a template class that takes a type parameter,
 * in this case, `char`. The `player` object has a method `get_symbol()`
 *
 * @return The function `has_immediate_win` returns a boolean value indicating whether the player has
 * an immediate win on the board. If there is a move that results in a win for the player, the function
 * returns true. Otherwise, it returns false.
 */
bool FourByFour_AI::has_immediate_win(const FourByFour_Board &board, Player<char> *player)
{
    if (!player)
        return false;

    char symbol = player->get_symbol();
    auto moves = generate_moves(board, symbol);

    for (const auto &move : moves)
    {
        FourByFour_Board next(board);
        next.update_board(const_cast<FourByFour_Move *>(&move));

        if (next.is_win(player))
        {
            return true;
        }
    }

    return false;
}

/**
 * The evaluate function in the FourByFour_AI class calculates a score based on mobility, center
 * control, threats, and immediate win conditions for a given game board state.
 *
 * @param board The `board` parameter represents the current state of the game board in the FourByFour
 * game. It contains information about the positions of symbols on the board.
 * @param max_symbol The `max_symbol` parameter represents the symbol used by the maximizing player in
 * the game. In many two-player games like Tic-Tac-Toe or Connect Four, players are represented by
 * symbols such as 'X' or 'O'. The `max_symbol` is the symbol used by the player whose
 * @param min_symbol The `min_symbol` parameter in the `evaluate` function represents the symbol used
 * by the opponent player in the game. It is necessary to differentiate between the symbols used by the
 * two players (max and min) to evaluate the game state accurately.
 *
 * @return The evaluate function returns an integer score that represents the evaluation of the current
 * game state based on various factors such as mobility difference, center control, threats, and quick
 * tactical cues. The score is calculated by summing up the contributions from these factors, and it is
 * used to determine the best move for the AI player in the FourByFour game.
 */
int FourByFour_AI::evaluate(
    const FourByFour_Board &board,
    char max_symbol,
    char min_symbol)
{
    int score = 0;

    // Mobility difference
    int my_mobility = count_mobility(board, max_symbol);
    int opp_mobility = count_mobility(board, min_symbol);
    score += (my_mobility - opp_mobility);

    // Center control
    int my_center = count_center_control(board, max_symbol);
    int opp_center = count_center_control(board, min_symbol);
    score += 2 * (my_center - opp_center);

    // Threats (two-in-a-row with open third)
    int my_threats = count_threats(board, max_symbol);
    int opp_threats = count_threats(board, min_symbol);
    score += 3 * (my_threats - opp_threats);

    // Quick tactical cues: winning move available / threat against us
    // We use lightweight dummy players to reuse is_win.
    Player<char> max_p("max", max_symbol, PlayerType::COMPUTER);
    Player<char> min_p("min", min_symbol, PlayerType::COMPUTER);
    if (has_immediate_win(board, &max_p))
    {
        return INF / 2; // strong incentive
    }
    if (has_immediate_win(board, &min_p))
    {
        return -INF / 2; // urgent to defend
    }

    return score;
}

/**
 * The above function implements the minimax algorithm with alpha-beta pruning for a FourByFour game AI
 * to determine the best move based on maximizing player's symbol and minimizing player's symbol.
 *
 * @param board The `board` parameter represents the current state of the game board in the FourByFour
 * game. It is of type `FourByFour_Board`, which likely contains information about the positions of the
 * game pieces.
 * @param me The `me` parameter represents the player object for the current player (AI) in the minimax
 * algorithm. It is used to determine the moves and evaluate the board state from the perspective of
 * the AI player during the minimax search.
 * @param opp The `opp` parameter in the `minimax` function represents the opponent player in the game.
 * It is a pointer to a `Player<char>` object, which likely contains information about the opponent's
 * moves, symbols, and other relevant data for the game being played. This parameter is used in the
 * @param depth The `depth` parameter in the `minimax` function represents the current depth in the
 * game tree that the algorithm is exploring. It is used to control the depth of the search and
 * determine when to stop the recursive calls and evaluate the board state.
 * @param alpha Alpha is the best value that the maximizing player can guarantee at that level or
 * above. It represents the minimum score that the maximizing player is assured of.
 * @param beta In the minimax algorithm, the parameter `beta` represents the maximum score that the
 * minimizing player (opponent) is assured of. It is used in conjunction with the `alpha` parameter to
 * perform alpha-beta pruning, which helps in reducing the number of nodes that need to be evaluated in
 * the search
 * @param maximizing The `maximizing` parameter in the `minimax` function indicates whether the current
 * player is maximizing or not. When `maximizing` is true, it means that the player is trying to
 * maximize their score in the game tree, and when it's false, the player is trying to
 * @param max_symbol The `max_symbol` parameter in the `minimax` function represents the symbol used by
 * the maximizing player in the game. This symbol is typically associated with the player who is trying
 * to maximize their score or chances of winning in the game. In the context of your code snippet,
 * `max_symbol`
 * @param min_symbol The `min_symbol` parameter in the `minimax` function represents the symbol used by
 * the opponent player in the game. It is necessary to differentiate between the symbols used by the
 * two players (your player represented by `max_symbol` and the opponent player represented by
 * `min_symbol`) for evaluation and
 *
 * @return The `minimax` function is returning an integer value representing the evaluation of the
 * current board state based on the minimax algorithm. The evaluation can be a score indicating the
 * desirability of the board state for the maximizing player (`me`) or the minimizing player (`opp`).
 * The function calculates this evaluation recursively by exploring possible moves and choosing the
 * best move for the current player while considering the opponent's moves
 */
int FourByFour_AI::minimax(
    FourByFour_Board &board,
    Player<char> *me,
    Player<char> *opp,
    int depth,
    int alpha,
    int beta,
    bool maximizing,
    char max_symbol,
    char min_symbol)
{
    // Terminal checks based on the current board state.
    if (board.is_win(me))
    {
        return INF - (DEFAULT_DEPTH - depth); // Prefer faster wins
    }

    if (board.is_win(opp))
    {
        return -INF + (DEFAULT_DEPTH - depth); // Prefer slower losses
    }

    if (depth == 0)
    {
        return evaluate(board, max_symbol, min_symbol);
    }

    char current_symbol = maximizing ? max_symbol : min_symbol;
    std::vector<FourByFour_Move> moves = generate_moves(board, current_symbol);

    // If no moves, evaluate the static position.
    if (moves.empty())
    {
        return evaluate(board, max_symbol, min_symbol);
    }

    if (maximizing)
    {
        int max_eval = -INF;

        for (const auto &move : moves)
        {
            FourByFour_Board next(board);
            next.update_board(const_cast<FourByFour_Move *>(&move));

            int eval = minimax(next, me, opp, depth - 1, alpha, beta,
                               false, max_symbol, min_symbol);

            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);

            if (beta <= alpha)
            {
                break; // Beta cutoff
            }
        }

        return max_eval;
    }
    else
    {
        int min_eval = INF;

        for (const auto &move : moves)
        {
            FourByFour_Board next(board);
            next.update_board(const_cast<FourByFour_Move *>(&move));

            int eval = minimax(next, me, opp, depth - 1, alpha, beta,
                               true, max_symbol, min_symbol);

            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);

            if (beta <= alpha)
            {
                break; // Alpha cutoff
            }
        }

        return min_eval;
    }
}

/**
 * The function `get_best_move` implements a minimax algorithm with alpha-beta pruning to find the best
 * move for a player in a FourByFour game.
 *
 * @param board The `board` parameter represents the current state of the FourByFour game board. It is
 * a pointer to a `FourByFour_Board` object.
 * @param me The `me` parameter in the `get_best_move` function represents the player object for the AI
 * player that the function is trying to find the best move for. It contains information about the AI
 * player, such as its symbol (e.g., 'X' or 'O').
 * @param opp The `opp` parameter in the `get_best_move` function represents the opponent player in the
 * game. It is of type `Player<char>*`, which means it is a pointer to an object of the `Player` class
 * templated with `char`. The `opp` player object is used to
 * @param depth The `depth` parameter in the `get_best_move` function represents the depth of the
 * minimax algorithm. It determines how many moves ahead the AI will consider while evaluating the best
 * move. A higher depth value means the AI will look further into the future, but it also increases the
 * computational complexity of
 *
 * @return A pointer to the best move found by the AI algorithm is being returned.
 */
FourByFour_Move *FourByFour_AI::get_best_move(
    FourByFour_Board *board,
    Player<char> *me,
    Player<char> *opp,
    int depth)
{
    if (!board || !me || !opp)
        return nullptr;

    char my_symbol = me->get_symbol();
    char opp_symbol = opp->get_symbol();

    FourByFour_Board root = *board; // work on a copy
    std::vector<FourByFour_Move> moves = generate_moves(root, my_symbol);

    if (moves.empty())
    {
        return nullptr;
    }

    FourByFour_Move best_move = moves[0];
    int best_score = -INF;
    int alpha = -INF;
    int beta = INF;

    for (const auto &move : moves)
    {
        FourByFour_Board next(root);
        next.update_board(const_cast<FourByFour_Move *>(&move));

        // Immediate win check
        if (next.is_win(me))
        {
            return new FourByFour_Move(move);
        }

        // If the opponent has a direct winning reply, heavily penalize
        if (has_immediate_win(next, opp))
        {
            continue; // prefer any move that avoids giving a 1-ply loss
        }

        int score = minimax(next, me, opp, depth - 1, alpha, beta,
                            false, my_symbol, opp_symbol);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }

        alpha = std::max(alpha, score);
    }

    return new FourByFour_Move(best_move);
}