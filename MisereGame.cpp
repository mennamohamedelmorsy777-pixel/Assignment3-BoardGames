#include "MisereGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace bgf
{

    MisereGameBoard::MisereGameBoard()
        : Board<char>(3, 3, BLANK) {}

    bool MisereGameBoard::update_board(const bgf::Move<char> &move)
    {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y) || board[x][y] != BLANK)
        {
            return false;
        }

        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    bool MisereGameBoard::undo_move(const bgf::Move<char> &move)
    {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || board[x][y] == BLANK)
        {
            return false;
        }

        board[x][y] = BLANK;
        --n_moves;
        return true;
    }

    bool MisereGameBoard::is_win(const bgf::Player<char> &player) const
    {
        return false;
    }

    bool MisereGameBoard::is_lose(const bgf::Player<char> &player) const
    {
        char s = player.get_symbol();

        for (int i = 0; i < 3; ++i)
        {
            if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
                (board[0][i] == s && board[1][i] == s && board[2][i] == s))
            {
                return true;
            }
        }

        return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
               (board[0][2] == s && board[1][1] == s && board[2][0] == s);
    }

    bool MisereGameBoard::is_draw(const bgf::Player<char> &player) const
    {
        return n_moves == 9 && !is_lose(player);
    }

    std::unique_ptr<bgf::Board<char>> MisereGameBoard::clone() const
    {
        return std::make_unique<MisereGameBoard>(*this);
    }

    std::vector<bgf::Move<char>> MisereGameBoard::get_valid_moves(char symbol) const
    {
        std::vector<bgf::Move<char>> moves;
        moves.reserve(9 - n_moves);

        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < columns; ++j)
            {
                if (board[i][j] == BLANK)
                {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }
        return moves;
    }

    MisereGamePlayer::MisereGamePlayer(std::string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}

    std::optional<Move<char>> MisereGamePlayer::choose_move()
    {
        const Board<char> *board = this->get_board_ptr();
        if (!board)
            return std::nullopt;

        std::vector<Move<char>> moves = board->get_valid_moves(this->symbol);
        if (moves.empty())
            return std::nullopt;

        char opp = (this->symbol == 'X') ? 'O' : 'X';
        Player<char> opp_player("Opponent", opp, PlayerType::HUMAN);

        for (const auto &move : moves)
        {
            auto sim = board->clone();
            if (!sim || !sim->update_board(move))
            {
                continue;
            }
            if (!sim->is_lose(*this))
            {
                return move;
            }
        }

        return moves.front();
 
    }


        MisereGameUI::MisereGameUI(int width)
        : ConsoleUI<char>(width) {}

    std::array<std::shared_ptr<Player<char>>, 2> MisereGameUI::setup_players()
    {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        std::array<char, 2> symbols = {'X', 'O'};

        for (int i = 0; i < 2; ++i)
        {
            std::string label = "Player " + std::string(1, symbols[i]);
            std::string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(label);

            if (type == PlayerType::RANDOM)
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            else if (type == PlayerType::AI)
                players[i] = std::make_shared<MisereGamePlayer>(name, symbols[i]);
            else
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }

        return players;
    }

    std::optional<Move<char>> MisereGameUI::get_human_move(const Player<char> &player)
    {
        int x, y;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter x and y (0 to 2): ";

        while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
        }

        return Move<char>(x, y, player.get_symbol());
    }


    

}


// std::optional<Move<char>> MisereGamePlayer::choose_move() {
//     const Board<char>* board = this->get_board_ptr();
//     if (!board) {
//         return std::nullopt;
//     }

//     std::vector<Move<char>> moves = board->get_valid_moves(this->symbol);
//     if (moves.empty()) {
//         return std::nullopt;
//     }

//     char opp = (this->symbol == 'X') ? 'O' : 'X';
//     Player<char> opp_player("Opponent", opp, PlayerType::HUMAN);

//     for (const auto& move : moves) {
//         auto sim = board->clone();
//         if (!sim || !sim->update_board(move)) {
//             continue;
//         }
//         if (!sim->is_lose(*this)) {
//             return move;
//         }
//     }

//     return moves.front();
// }

// }
