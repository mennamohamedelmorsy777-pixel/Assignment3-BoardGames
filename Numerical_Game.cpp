#include "Numerical_Game.h"

NumericalBoard::NumericalBoard()
    :bgf::Board<int>(3 , 3 , BLANK){}

bool NumericalBoard::update_board(const bgf::Move<int> & move)
{
    int x=move.get_x();
    int y=move.get_y();
    int number=move.get_symbol();
    
    if (number < 1 || number >9 )
    {
        return false;
    }

    if ( !in_bounds(x, y) || board[x][y] !=BLANK )
    {
        return false;
    }

    if (used[number])
    {
        return false;
    }

    board[x][y]=number;
    used[number]=true;
    ++n_moves;
    return true;

}


bool NumericalBoard::undo_move(const bgf:: Move<int> &move)
{
    int x=move.get_x();
    int y=move.get_y();
    int number=move.get_symbol();

    if (number <1 || number >9)
    {
        return false;
    }
    
    if (!in_bounds(x , y) || board[x][y] != number )
    {
        return false;
    }

    if (!used[number])
    {
        return false;
    }

    board[x][y]=BLANK;
    used[number]=false;
    --n_moves;
    return true;

}

