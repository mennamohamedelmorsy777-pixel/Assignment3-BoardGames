#include "Infinity_Tic_Tac_Toe.h"


InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::three_in_row(char symbol)const
{
    //rows
    for(int i=0 ; i<3 ; i++)
    {
        if((board[i][0]==symbol) && (board[i][1]==symbol) && (board[i][2]==symbol) )
        {
            return true;
        }
    }
    //columns
    for(int j=0 ; j<3 ; j++)
    {
        if((board[0][j]==symbol) && (board[1][j]==symbol) && (board[2][j]==symbol) )
        {
            return true;
        }
    }

    //main daigonal
    if((board[0][0]==symbol) && (board[1][1]==symbol) && (board[2][2]==symbol))
    {
        return true;
    }
    //other diagonal
    if((board[0][2]==symbol) && (board[1][1]==symbol) && (board[2][0]==symbol))
    {
        return true;
    }
    return false;
    
}


bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = symbol;
    move_order.push_back({x , y});
    MoveRecord record;
    record.x=x;
    record.y=y;
    ++n_moves;

    if (n_moves>6)
    {
        if(!three_in_row(symbol))
        {
            auto oldest=move_order.front();
            int old_x=oldest.first;
            int old_y=oldest.second;

            record.removed_position=oldest;
            record.removed_symbol=board[old_x][old_y];

            board[old_x][old_y]=BLANK;
            move_order.pop_front();
        }
    }
   
    history.push_back(record);
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move)
{
    if(history.empty())
    {
        return false;
    }
    MoveRecord record=history.back();
    int x=record.x;
    int y=record.y;
    if(move.get_x()!=x || move.get_y()!=y || move.get_symbol() !=board[x][y])
    {
        return false;
    }
    board[x][y]=BLANK;
    if(!move_order.empty())
    {
        move_order.pop_back();
    }

    if(record.removed_position.has_value())
    {
        int old_x=record.removed_position->first;
        int old_y=record.removed_position->second;
        board[old_x][old_y]=record.removed_symbol;
        move_order.push_front(*record.removed_position);
    }

    n_moves--;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const 
{
    return three_in_row(player.get_symbol());
}
bool InfinityBoard::is_draw(const bgf::Player<char>& player) const 
{
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>>moves;
    for(int i=0 ; i<3; i++)
    {
        for(int j=0 ; j<3 ; j++)
        {
            if(board[i][j]==BLANK)
            {
                moves.push_back(bgf::Move<char>(i , j , symbol));
            }
        }
    }
    return moves;
}

// consoleUI
InfinityConsoleUI::InfinityConsoleUI() :  bgf::ConsoleUI<char>(3)
{
}
    

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    for (int i = 0; i < 2; i++)
    {
        char symbol = (i == 0) ? 'X' : 'O';
        std::cout << "player" << (i + 1) << "(" << symbol << ")" << "\n";
        std::cout << "1-Human\n";
        std::cout << "2-Random\n";
        std::cout << "Choose Player Type: ";

        int choice;
        std::cin >> choice;
        while (choice != 1 && choice != 2)
        {
            std::cout << "Invaild Choice(Please enter 1 or 2)";
            std::cin >> choice;
        }

        if (choice == 1)
        {
            std::string name = prompt_player_name("player");
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }

        else
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>("Random player", symbol);
        }
       
    }
    return players;
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

