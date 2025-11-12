#include "../../BoardGame_Classes.h"
using namespace std;

#ifndef XO_UI_H
#define XO_UI_H

class XO_UI : public UI<char> {
public:

    XO_UI();

    ~XO_UI() {};

    Player<char>* create_player(string& name, char symbol, PlayerType type);

    virtual Move<char>* get_move(Player<char>* player);
};

#endif //XO_UI_H