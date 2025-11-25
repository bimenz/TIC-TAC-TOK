#pragma once
#include "../../BoardGame_Classes.h"

using namespace std;

class XO_UI : public UI<char> {
public:
    XO_UI();

    ~XO_UI() {};

    Player<char> *create_player(string &name, char symbol, PlayerType type);
  
    virtual Move<char> *get_move(Player<char> *player);
};