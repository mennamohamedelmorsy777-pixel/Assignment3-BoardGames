#include "PyramidTic-Tac-Toe.h"
#include <iostream>
#include <memory>
#include <string>
#include <limits>


PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK)
{
    board[0][0] = INVALID;
    board[0][1] = INVALID;
    board[0][3] = INVALID;
    board[0][4] = INVALID;
    board[1][0] = INVALID;
    board[1][4] = INVALID;
}

bool PyramidBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if ((!in_bounds(x, y)) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = symbol;
    ++n_moves;
    return true;
}
bool PyramidBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if ((!in_bounds(x, y)) || board[x][y] != symbol)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();

    // Horizontal
    if ((board[1][1] == symbol) && (board[1][2] == symbol) && (board[1][3] == symbol))
    {
        return true;
    }
    if ((board[2][0] == symbol) && (board[2][1] == symbol) && (board[2][2] == symbol))
    {
        return true;
    }
    if ((board[2][1] == symbol) && (board[2][2] == symbol) && (board[2][3] == symbol))
    {
        return true;
    }
    if ((board[2][2] == symbol) && (board[2][3] == symbol) && (board[2][4] == symbol))
    {
        return true;
    }

    // vertival
    if ((board[0][2] == symbol) && (board[1][2] == symbol) && (board[2][2] == symbol))
    {
        return true;
    }

    // diagonals
    if ((board[0][2] == symbol) && (board[1][1] == symbol) && (board[2][0] == symbol))
    {
        return true;
    }
    if ((board[0][2] == symbol) && (board[1][3] == symbol) && (board[2][4] == symbol))
    {
        return true;
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char> &player) const
{
    return (n_moves == 9 && !is_win(player));
}

std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// Clone
std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
{
    return std::make_unique<PyramidBoard>(*this);
}

// Smart AI
PyramidAI::PyramidAI(std::string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

char PyramidAI::opponent_symbol() const
{
    return (get_symbol()=='X') ? 'O' : 'X';
}

int PyramidAI::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)){return 100 - depth;}
    if (sim_board.is_win(opp_probe)){return depth - 100;}
    if (sim_board.is_draw(self_probe)){return 0;}

    char curr_symbol= is_maximizing? get_symbol():opponent_symbol();
    auto moves=sim_board.get_valid_moves(curr_symbol);
    if(moves.empty())
    {
        return 0;
    }
    if(is_maximizing)
    {
        int best_score=std::numeric_limits<int>::min();
        for(const auto& move:moves)
        {
            sim_board.update_board(move);
            int score=minimax(sim_board, depth+1  , false);
            sim_board.undo_move(move);
            best_score=std::max(score , best_score);
        }
        return best_score;
    }
    else
    {
        int best_score=std::numeric_limits<int>::max();
        for(const auto& move:moves)
        {
            sim_board.update_board(move);
            int score=minimax(sim_board, depth+1  , true);
            sim_board.undo_move(move);
            best_score=std::min(score , best_score);
        }
        return best_score;
    }
}
std::optional<bgf::Move<char>> PyramidAI::choose_move()
{
    const bgf::Board<char>* board= this->get_board_ptr();
    
    if(!board)
    {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>>simBoard= board->clone();

    if(!simBoard)
    {
        return std::nullopt;
    }
    auto ai_moves=simBoard->get_valid_moves(this->symbol);
    if(ai_moves.empty())
    {
        return std::nullopt;
    }
    
    int best_score=std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>>best_move=std::nullopt;
    for(const auto &move: ai_moves)
    {
        simBoard->update_board(move);
        int score=minimax(*simBoard , 0  , false);
        simBoard->undo_move(move);
        if(score>best_score)
        {
            best_score=score;
            best_move=move;
        }
    }
    return best_move;
}



// Console UI
PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; i++)
    {
        char symbol = (i == 0) ? 'X' : 'O';
        std::cout << "player" << (i + 1) << "(" << symbol << ")" << "\n";
        std::cout << "1-Human\n";
        std::cout << "2-Random\n";
        std::cout << "3-Smart AI\n";
        std::cout << "Choose Player Type: ";

        int choice;
        std::cin >> choice;
        while (choice < 1 || choice > 3)
        {
            std::cout << "Invaild Choice(Please enter 1 or 2 or 3)";
            std::cin >> choice;
        }

        if (choice == 1)
        {
            std::string name = prompt_player_name("player");
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }

        else if (choice==2)
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>("Random player", symbol);
        }
        else
        {
            players[i]=std::make_shared<PyramidAI>("Smart AI" , symbol);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;

    std::cout << player.get_name() << "(" << player.get_symbol() << ")\n";
    std::cout << "Enter row column: ";
    std::cin >> x >> y;
    return bgf::Move<char>(x, y, player.get_symbol());
}