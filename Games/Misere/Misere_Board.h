
#ifndef GAME_MISERE_BOARD_H
#define GAME_MISERE_BOARD_H

#include "../../BoardGame_Classes.h"


class Misere_Board : public Board<char> {
private:
  char blank_symbol = '.'; ///< Character used to represent an empty cell on the board.

public:
  Misere_Board();

  bool update_board(Move<char>* move) override;

  bool is_win(Player<char>*) override{ return false; };

  bool is_lose(Player<char>* player) override ;

  bool is_draw(Player<char>* player) override;

  bool game_is_over(Player<char>* player) override;
};


#endif //GAME_MISÈRE_BOARD_H