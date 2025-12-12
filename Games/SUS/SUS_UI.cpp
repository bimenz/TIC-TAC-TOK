#include <iostream>
#include <iomanip>
#include <cctype>
#include "SUS_UI.h"
#include "../../Display.h"

using namespace std;

/**
 * @class SUS_UI
 * @brief User interface for the SUS (suspicion) Tic-Tac-Toe game variant.
 *
 * SUS_UI handles all user input and output for the SUS game.
 * It manages special player setup where players are assigned S and U symbols,
 * and handles both human and computer player moves.
 *
 * @see SUS_Board for the game logic
 * @see UI for the base class
 */

/**
 * @brief Constructor for SUS_UI.
 *
 * Initializes the UI with the game title "SUSpicious".
 */
SUS_UI::SUS_UI() : UI<char>("Welcome to SUSpicious", 3) {}

/**
 * @brief Creates a player of the specified type.
 *
 * Factory method that creates either a human or computer player.
 *
 * @param name Reference to a string containing the player's name.
 * @param symbol The character symbol ('S' or 'U').
 * @param type The type of player (HUMAN or COMPUTER).
 *
 * @return Pointer to the newly created Player<char> object.
 */
Player<char> *SUS_UI::create_player(string &name, char symbol, PlayerType type)
{
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Player<char> **SUS_UI::setup_players()
{
    Player<char> **players = new Player<char> *[2];
    vector<string> type_options = {"Human", "Computer"};

    string nameS = get_player_name("Player S");
    PlayerType typeS = get_player_type_choice("Player S", type_options);
    players[0] = create_player(nameS, static_cast<char>('S'), typeS);

    string nameU = get_player_name("Player U");
    PlayerType typeO = get_player_type_choice("Player U", type_options);
    players[1] = create_player(nameU, static_cast<char>('U'), typeO);

    return players;
}

/**
 * @brief Retrieves the next move from a player.
 *
 * Gets the player's next move based on the player type:
 * - For HUMAN players: prompts for input of x and y coordinates (0-2)
 * - For COMPUTER players: generates random coordinates
 *
 * @param player Pointer to the current Player<char> whose turn it is.
 *
 * @return Pointer to a Move<char> representing the player's move.
 *         The move contains coordinates and the player's symbol (S or U).
 *
 * @see Move for the move class
 */
Move<char> *SUS_UI::get_move(Player<char> *player)
{
    int x, y;

    if (player->get_type() == PlayerType::HUMAN)
    {
        cout << "\nPlease enter your move x and y (0 to 2): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER)
    {
        SUS::SUS_AI AI;
        SUS_Board *board = dynamic_cast<SUS_Board *>(player->get_board_ptr());

        char opponent_symbol = (player->get_symbol() == 'X') ? 'O' : 'X';
        Player<char> opponent("Opponent", opponent_symbol, PlayerType::HUMAN);

        AI_move<char> best_move = AI.get_best_move(board, player, &opponent);

        if (best_move.move != nullptr)
        {
            x = best_move.move->get_x();
            y = best_move.move->get_y();
            delete best_move.move;
        }
    }
    return new Move<char>(x, y, player->get_symbol());
}

void SUS_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'S', 'U', ' ');
}