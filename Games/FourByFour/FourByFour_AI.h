#ifndef FOURXFOUR_AI_H
#define FOURXFOUR_AI_H

#include "FourByFour_Board.h"
#include "FourByFour_Move.h"
#include "../../BoardGame_Classes.h"
#include <vector>

class FourByFour_AI {
public:
    static const int INF;
    static const int DEFAULT_DEPTH = 6;
    static const int DX[4];
    static const int DY[4];

    static FourByFour_Move* get_best_move(
        FourByFour_Board* board,
        Player<char>* me,
        Player<char>* opp,
        int depth = DEFAULT_DEPTH
    );

private:
    static int minimax(
        FourByFour_Board& board,
        Player<char>* me,
        Player<char>* opp,
        int depth,
        int alpha,
        int beta,
        bool maximizing,
        char max_symbol,
        char min_symbol
    );

    static std::vector<FourByFour_Move> generate_moves(
        const FourByFour_Board& board,
        char symbol
    );

    static int evaluate(
        const FourByFour_Board& board,
        char max_symbol,
        char min_symbol
    );

    static bool in_bounds(int x, int y);
    static int count_mobility(const FourByFour_Board& board, char symbol);
    static int count_center_control(const FourByFour_Board& board, char symbol);
    static int count_threats(const FourByFour_Board& board, char symbol);
    static bool has_immediate_win(const FourByFour_Board& board, Player<char>* player);
};

#endif // FOURXFOUR_AI_H