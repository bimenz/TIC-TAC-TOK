
#ifndef GAME_MISÈRE_UI_H
#define GAME_MISÈRE_UI_H
#include <string>
#include "BoardGame_Classes.h"


class Misere_UI : public UI<char> {
public:

  Misere_UI();

  ~Misere_UI() override = default;

  Player<char>* create_player(string& name, char symbol, PlayerType type) override;

  virtual Move<char>* get_move(Player<char>* player);
};


#endif //GAME_MISÈRE_UI_H