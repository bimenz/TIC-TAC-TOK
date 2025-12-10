#ifndef PYRAMID_AI_H
#define PYRAMID_AI_H

#include "Pyramid_Board.h"
#include "../../BoardGame_Classes.h"
#include <vector>
#include <utility>

class Pyramid_AI {
public:
    static const int INF;
    static const int DEFAULT_DEPTH = 9;

    static Move<char>* get_best_move(
        Pyramid_Board* board,
        Player<char>* me,
        Player<char>* opp,
        int depth = DEFAULT_DEPTH
    );

private:
    static int minimax(
        Pyramid_Board& board,
        Player<char>* me,
        Player<char>* opp,
        int depth,
        int alpha,
        int beta,
        bool maximizing,
        char max_symbol,
        char min_symbol
    );

    static vector<pair<int, int>> generate_moves(const Pyramid_Board& board);

    static int evaluate(
        Pyramid_Board& board,
        char max_symbol,
        char min_symbol
    );

    static bool is_valid_cell(int row, int col);
    static int count_line_potential(const Pyramid_Board& board, char symbol, char opp_symbol);
    static bool has_immediate_win(Pyramid_Board& board, Player<char>* player, char symbol);
};

#endif