#include "../../BoardGame_Classes.h"
#include <queue>

using namespace std;
#ifndef INF_Board_H
#define INF_Board_H

class INF_Board : public Board<char> {
private:
    char blank_symbol = '.'; ///< Character used to represent an empty cell on the board.
    queue<pair<int,int>>q;
    int count=0;
public:
    INF_Board();

    bool update_board(Move<char>* move);

    bool is_win(Player<char>* player);

    bool is_lose(Player<char>*) { return false; };

    bool is_draw(Player<char>* player);

    bool game_is_over(Player<char>* player);
};

#endif //INF_Board_H