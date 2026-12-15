#include "4x4Tic-Tac-Toe.h"
#include <cstdlib>
#include <algorithm>
#include <limits>

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK)
{
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!move.has_origin())
    {
        return false;
    }

    int formX = move.get_from_x().value();
    int formY = move.get_from_y().value();

    if (!in_bounds(x, y) || !in_bounds(formX, formY))
    {
        return false;
    }

    if (board[formX][formY] != symbol)
    {
        return false;
    }

    if (board[x][y] != BLANK)
    {
        return false;
    }

    int row_diff = std::abs(formX - x);
    int col_diff = std::abs(formY - y);

    if (row_diff + col_diff != 1)
    {
        return false;
    }

    board[formX][formY] = BLANK;
    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char> &move)
{
    if (!move.has_origin())
    {
        return false;
    }

    int x = move.get_x();
    int y = move.get_y();

    int formX = move.get_from_x().value();
    int formY = move.get_from_y().value();

    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || !in_bounds(formX, formY))
    {
        return false;
    }

    if (board[x][y] != symbol)
    {
        return false;
    }
    if (board[formX][formY] != BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    board[formX][formY] = symbol;
    --n_moves;
    return true;    
}

bool FourByFourBoard::is_win(const bgf::Player<char> &player) const
{

    char symbol = player.get_symbol();

    int dx[] = {1, 0, 1, 1};
    int dy[] = {0, 1, 1, -1};

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (board[i][j] != symbol)
            {
                continue;
            }
            for (int d = 0; d < 4; ++d)
            {
                int x1 = i + dx[d];
                int y1 = j + dy[d];

                int x2 = i + 2 * dx[d];
                int y2 = j + 2 * dy[d];

                if (in_bounds(x2, y2))
                {
                    if ((board[x1][y1] == symbol) && (board[x2][y2] == symbol))
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char> &player) const
{
    return ((get_valid_moves('X').empty()) && (get_valid_moves('O').empty()));
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const
{
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            if (board[i][j] != symbol)
            {
                continue;
            }
            for (int d = 0; d < 4; ++d)
            {
                int newX = i + dx[d];
                int newY = j + dy[d];

                if ((in_bounds(newX, newY)) && (board[newX][newY] == BLANK))
                {
                    moves.emplace_back(newX, newY, symbol, i, j);
                }
            }
        }
    }

    return moves;
}



//FourByFour AI
FourByFourAI::FourByFourAI(std::string name, char symbol):bgf::Player<char>(std::move(name) , symbol , bgf::PlayerType::AI)
{
}

char FourByFourAI::opponent_symbol()const
{
    return (this->symbol=='X')? 'O' :'X';
}


//Evaluate
int FourByFourAI::evaluate(const bgf::Board<char>& simBoard) const
{
    int score=0;
    char ai=this->symbol;
    char opp=opponent_symbol();

    const int values[]={0, 3 , 30 , 300};
    const int dx[]={1, 0 , 1 , 1};
    const int dy[]={0, 1 , 1 , -1};

    for (int i=0 ; i<4 ; ++i)
    {
        for (int j =0 ; j<4 ; ++j)
        {
            for (int d=0 ; d<4 ; ++d)
            {
                int ai_count=0;
                int opp_count=0;
                bool inzone=true;
                for (int k=0 ; k<3 ; ++k)
                {
                    int x = i+k*dx[d];
                    int y = j+k*dy[d];
                    if (!simBoard.in_bounds(x, y))
                    {
                        inzone=false;
                        break;
                    }
                    char cell=simBoard.get_cell(x,y);
                    if (cell==ai)
                    {
                        ++ai_count;
                    }
                    else if (cell==opp)
                    {
                        ++opp_count;
                    }
                }

                if (!inzone)
                {
                    continue;

                }
                if (opp_count==0)
                {
                    score +=values[ai_count];
                }
                if (ai_count==0)
                {
                    score -= values[opp_count];
                }

            }
        }
    }
    return score;
}

// Minimax
int FourByFourAI::minimax(bgf::Board<char>& sim_board , int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name , this->symbol , bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("opponent" , opponent_symbol() , bgf::PlayerType::HUMAN);
    
    if (sim_board.is_win(self_probe)){return 100000-depth;}
    if (sim_board.is_win(opp_probe)){return depth-100000;}
    if (sim_board.is_draw(self_probe)){return 0;}
    
    if (depth==4)
    {
        return evaluate(sim_board);
    }

    char curr_symbol;
    if (is_maximizing){curr_symbol=this->symbol;}
    else {curr_symbol=opponent_symbol();}

    auto moves=sim_board.get_valid_moves(curr_symbol);
    if (moves.empty())
    {
        return evaluate(sim_board);
    }

    if (is_maximizing)
    {
        int best_score=std::numeric_limits<int>::min();
        for(const auto&move :moves)
        {
            sim_board.update_board(move);
            int score=minimax(sim_board, depth+1  , false);
            sim_board.undo_move(move);
            best_score=std::max(score , best_score);
        }
        return best_score;
    }
    else{
        int best_score=std::numeric_limits<int>::max();
        for(const auto& move: moves)
        {
            sim_board.update_board(move);
            int score=minimax(sim_board , depth+1 , true);
            sim_board.undo_move(move);
            best_score=std::min(score , best_score);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FourByFourAI::choose_move()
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


//Console UI
FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(4)
{
}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players()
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
            players[i]=std::make_shared<bgf::RandomPlayer<char>>("Random player" , symbol);
        }

        else
        {
            players[i]=std::make_shared<FourByFourAI>("Smart AI" ,symbol );
        }
    }
    return players;
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int fromX , fromY;
    int toX, toY;
    
    std::cout << player.get_name() << "(" <<player.get_symbol() << ")\n";
    std::cout << "enter current position (row column): ";
    std::cin >> fromX >>fromY;
    std::cout << "enter destination position (row column): ";
    std::cin>> toX >> toY;

    return bgf::Move<char>(toX , toY , player.get_symbol() , fromX , fromY);
}
