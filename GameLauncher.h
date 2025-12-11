#pragma once

#include "Games/XO/XO.h"
#include "Games/InfinityXO/INF.h"
#include "Games/Misere/Misere.h"
#include "Games/PyramidXO/Pyramid.h"
#include "Games/ConnectFour/ConnectFour.h"
#include "Games/NumXO/NumXO.h"
#include "Games/SUS/SUS.h"
#include "Games/FourByFour/FourByFour.h"
#include "Games/WordXO/WordXO.h"
#include "Games/UltimateXO/Ultimate.h"
#include "Games/Diamond/Diamond.h"
#include "Games/Memory/Memory.h"
#include "Games/FiveByFive/FiveByFive.h"
#include "Games/Obstacles/Obstacles.h"

using namespace std;

template <typename T>

void cleanup(Board<T> *board, Player<T> **players, UI<T> *ui)
{
    delete board;
    for (int i = 0; i < 2; ++i)
    {
        delete players[i];
    }
    delete[] players;
    delete ui;
}

inline void launchXO()
{
    UI<char> *game_ui = new XO_UI();
    Board<char> *xo_board = new X_O_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

inline void launchINF()
{
    UI<char> *game_ui = new INF_UI();
    Board<char> *xo_board = new INF_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

inline void launchMisere()
{
    UI<char> *game_ui = new Misere_UI();
    Board<char> *xo_board = new Misere_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}


inline void launchPyramid()
{
    UI<char> *game_ui = new Pyramid_UI();
    Board<char> *py_board = new Pyramid_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> pyramid_game(py_board, players, game_ui);
    pyramid_game.run();
    cleanup(py_board, players, game_ui);
}

inline void launchConnectFour()
{
    UI<char> *game_ui = new ConnectFour_UI();
    Board<char> *xo_board = new ConnectFour_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

inline void launchSUS()
{
    UI<char> *game_ui = new SUS_UI();
    Board<char> *xo_board = new SUS_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

inline void launchWordXO()
{
    UI<char> *game_ui = new WordXO_UI();
    Board<char> *xo_board = new WordXO_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

inline void launchNumXO()
{
    UI<int> *game_ui = new NumXO_UI();
    Board<int> *xo_board = new NumXO_Board();
    Player<int> **players = game_ui->setup_players();
    GameManager<int> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

inline void launchMemory()
{
    UI<char> *game_ui = new Memory_UI();
    Board<char> *xo_board = new Memory_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

inline void launchDiamond()
{
    UI<char> *game_ui = new Diamond_UI();
    Board<char>* xo_board = new Diamond_Board();
    Player<char>** players = game_ui->setup_players();
    GameManager x_o_game(xo_board, players, game_ui);

    x_o_game.run();

    cleanup(xo_board,players,game_ui);
}

inline void launchFourByFour() {
    UI<char> *game_ui = new FourByFour_UI();
	
    Board<char> *fourByFour_board = new FourByFour_Board();

    Player<char> **players = game_ui->setup_players();

    GameManager<char> FourByFour_game(fourByFour_board, players, game_ui);

    FourByFour_game.run();

    cleanup(fourByFour_board, players, game_ui);
}

inline void launchUltimateXO()
{
    UI<char> *game_ui = new Ultimate_UI();
    Board<char> *xo_board = new Ultimate_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager<char> x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}


inline void launchFiveByFive()
{
    UI<char> *game_ui = new FiveByFive_UI();
    Board<char> *xo_board = new FiveByFive_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}
inline void launchObstacles()
{
    UI<char> *game_ui = new Obstacles_UI();
    Board<char> *xo_board = new Obstacles_Board();
    Player<char> **players = game_ui->setup_players();
    GameManager x_o_game(xo_board, players, game_ui);
    x_o_game.run();
    cleanup(xo_board, players, game_ui);
}

