#include "Pyramid_UI.h"
#include "Pyramid_AI.h"
#include "../../Display.h"

#include <iostream>
#include <limits>
#include <vector>

using namespace std;

Pyramid_UI::Pyramid_UI()
    : UI<char>("Welcome to Pyramid Tic-Tac-Toe! Reach the apex with three in a row.", 3) {}

Player<char>* Pyramid_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}

Move<char>* Pyramid_UI::get_move(Player<char>* player) {
    int x = 0;
    int y = 0;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nEnter row (0-2) and column (0-4). "
                "Only the pyramid cells are valid (top center, middle trio, base five).\n";
        cout << "Row Column: ";
        cin >> x >> y;

        while (!cin) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter two integers (row column): ";
            cin >> x >> y;
        }
    } else {
        // AI or COMPUTER player - use minimax
        Board<char>* board = player->get_board_ptr();
        Pyramid_Board* pyramid_board = dynamic_cast<Pyramid_Board*>(board);
        
        if (pyramid_board) {
            // Create a temporary opponent player for AI calculation
            char opp_symbol = (player->get_symbol() == 'X') ? 'O' : 'X';
            Player<char> temp_opp("Opponent", opp_symbol, PlayerType::COMPUTER);
            
            // Get best move from AI (depth 9 = full search for pyramid)
            Move<char>* best_move = Pyramid_AI::get_best_move(
                pyramid_board,
                player,
                &temp_opp,
                Pyramid_AI::DEFAULT_DEPTH
            );
            
            if (best_move) {
                return best_move;
            }
        }
        
        // Fallback to random if AI fails or board cast fails
        auto matrix = board->get_board_matrix();
        vector<pair<int, int>> choices;
        for (int r = 0; r < board->get_rows(); ++r) {
            for (int c = 0; c < board->get_columns(); ++c) {
                if (matrix[r][c] == '.') {
                    choices.emplace_back(r, c);
                }
            }
        }

        if (!choices.empty()) {
            const auto pick = choices[rand() % choices.size()];
            x = pick.first;
            y = pick.second;
        }
    }

    return new Move<char>(x, y, player->get_symbol());
}

void Pyramid_UI::display_board_matrix(const vector<vector<char>> &matrix) const{
    Display::display_board(matrix, BoardShape::PYRAMID, 'X', 'O', '.');
}
