#include "FourByFour_UI.h"
#include "FourByFour_AI.h"
#include "../../Display.h"

#include <array>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

/* The code snippet you provided defines a namespace that contains a struct `Direction`, an array
`kDirections` of `Direction` objects, functions `in_bounds`, `get_available_directions`, and
`clear_input`. */
namespace
{

    struct Direction
    {
        char code;
        int dx, dy;
        const char *label;
    };

    const array<Direction, 4> kDirections = {{{'u', -1, 0, "up"},
                                              {'d', 1, 0, "down"},
                                              {'l', 0, -1, "left"},
                                              {'r', 0, 1, "right"}}};

    bool in_bounds(int x, int y, int rows, int cols)
    {
        return x >= 0 && y >= 0 && x < rows && y < cols;
    }

    vector<const Direction *> get_available_directions(
        const vector<vector<char>> &board,
        int x, int y)
    {
        vector<const Direction *> result;

        int rows = board.size();
        int cols = rows ? board[0].size() : 0;

        for (const auto &dir : kDirections)
        {
            int nx = x + dir.dx;
            int ny = y + dir.dy;

            if (!in_bounds(nx, ny, rows, cols))
                continue;
            if (board[nx][ny] != ' ')
                continue;

            result.push_back(&dir);
        }

        return result;
    }

    void clear_input()
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

} // namespace

/**
 * The FourByFour_UI constructor initializes a user interface for a 4x4 Tic-Tac-Toe game with a welcome
 * message.
 */
FourByFour_UI::FourByFour_UI() : UI<char>("Welcome to 4x4 Tic-Tac-Toe", 5) {}

/**
 * The function creates a player object with a specified name, symbol, and type, and outputs a message
 * indicating the type of player being created.
 *
 * @param name The `name` parameter is a reference to a string that represents the name of the player
 * being created.
 * @param symbol The `symbol` parameter in the `create_player` function represents the character symbol
 * that will be used to represent the player in the game. It could be any character such as 'X', 'O',
 * 'A', etc.
 * @param type The `type` parameter in the `create_player` function is of type `PlayerType`. It is used
 * to specify whether the player being created is a human player or a computer player.
 *
 * @return A pointer to a `Player<char>` object is being returned.
 */
Player<char> *FourByFour_UI::create_player(string &name, char symbol, PlayerType type)
{
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
         << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

/**
 * The function `get_move` in the `FourByFour_UI` class handles player moves in a game, allowing a
 * computer player to make strategic moves based on AI or fall back to random moves (shouldn't happen), and prompting
 * human players to input their moves.
 *
 * @param player The `player` parameter in the provided code snippet is an object representing a player
 * in a game. It contains information such as the player's name, symbol (e.g., 'X' or 'O'), type
 * (COMPUTER or HUMAN), and a pointer to the game board the player
 *
 * @return A pointer to a `FourByFour_Move` object is being returned.
 */
Move<char> *FourByFour_UI::get_move(Player<char> *player)
{
    if (!player)
        return nullptr;

    Board<char> *board = player->get_board_ptr();
    if (!board)
        return nullptr;

    char symbol = player->get_symbol();
    auto matrix = board->get_board_matrix();

    if (player->get_type() == PlayerType::COMPUTER)
    {
        auto *concrete_board = dynamic_cast<FourByFour_Board *>(board);
        char opp_symbol = (symbol == 'X') ? 'O' : 'X';
        Player<char> temp_opp("Opponent", opp_symbol, PlayerType::HUMAN);

        FourByFour_Move *ai_move = FourByFour_AI::get_best_move(
            concrete_board,
            player,
            &temp_opp,
            FourByFour_AI::DEFAULT_DEPTH);

        if (ai_move != nullptr)
        {
            cout << player->get_name() << " moves from ("
                 << ai_move->get_src_x() << ", " << ai_move->get_src_y()
                 << ") to (" << ai_move->get_dst_x() << ", " << ai_move->get_dst_y() << ").\n";
            return ai_move;
        }

        // Fallback to random if AI returns null (shouldn't happen)
        cout << "AI found no moves, falling back to random.\n";
        vector<tuple<int, int, const Direction *>> options;

        for (int x = 0; x < matrix.size(); x++)
        {
            for (int y = 0; y < matrix[x].size(); y++)
            {
                if (matrix[x][y] != symbol)
                    continue;

                for (auto *dir : get_available_directions(matrix, x, y))
                {
                    options.push_back({x, y, dir});
                }
            }
        }

        if (options.empty())
        {
            cout << player->get_name() << " has no available moves.\n";
            return nullptr;
        }

        auto [sx, sy, dir] = options[rand() % options.size()];
        int dx = sx + dir->dx;
        int dy = sy + dir->dy;

        cout << player->get_name() << " (random) moves (" << sx << ", " << sy << ") "
             << dir->label << " to (" << dx << ", " << dy << ").\n";

        return new FourByFour_Move(sx, sy, dx, dy, symbol);
    }

    // Human player
    while (true)
    {
        int sx, sy;
        cout << "\nEnter source coordinates (row col) for your piece (0 to 3): ";

        if (!(cin >> sx >> sy))
        {
            clear_input();
            cout << "Invalid input. Please enter numbers.\n";
            continue;
        }

        if (!in_bounds(sx, sy, board->get_rows(), board->get_columns()))
        {
            cout << "Coordinates out of range. Try again.\n";
            continue;
        }

        if (matrix[sx][sy] != symbol)
        {
            cout << "That cell does not contain one of your pieces. Try again.\n";
            continue;
        }

        auto dirs = get_available_directions(matrix, sx, sy);

        if (dirs.empty())
        {
            cout << "Selected piece has no available moves. Choose another piece.\n";
            continue;
        }

        cout << "Available directions:\n";
        for (auto *dir : dirs)
        {
            cout << "  [" << dir->code << "] " << dir->label
                 << " -> (" << sx + dir->dx << ", " << sy + dir->dy << ")\n";
        }

        cout << "Choose direction (u/d/l/r): ";
        char choice;
        cin >> choice;
        choice = tolower(choice);

        const Direction *selected = nullptr;
        for (auto *dir : dirs)
        {
            if (dir->code == choice)
            {
                selected = dir;
                break;
            }
        }

        if (!selected)
        {
            cout << "Invalid direction choice. Try again.\n";
            continue;
        }

        int dx = sx + selected->dx;
        int dy = sy + selected->dy;

        return new FourByFour_Move(sx, sy, dx, dy, symbol);
    }

    
}

//display_rectangle(board, player1_symbol, player2_symbol, blank_symbol);
void FourByFour_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    Display::display_board(matrix, BoardShape::RECTANGLE, 'X', 'O', ' ');
}