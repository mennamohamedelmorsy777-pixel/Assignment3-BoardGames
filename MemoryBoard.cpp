#include "MemoryBoard.h"
bool MemoryBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!this->in_bounds(x, y))
        return false;

    if (played[x][y])
        return false;

    played[x][y] = true;
    this->board[x][y] = move.get_symbol();

    this->n_moves++;

    return true;
}
std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const
{
    auto display = this->board;

    for (int i = 0; i < this->rows; i++)
    {
        for (int j = 0; j < this->columns; j++)
        {
            if (played[i][j])
            {
                display[i][j] = '-';
            }
        }
    }

    return display;
}

bool MemoryBoard::is_win(const bgf::Player<char> &player) const
{
    char symbol = player.get_symbol();

    for (int i = 0; i < this->rows; i++)
    {
        if (this->board[i][0] == symbol &&
            this->board[i][1] == symbol &&
            this->board[i][2] == symbol)
            return true;
    }

    for (int j = 0; j < this->columns; j++)
    {
        if (this->board[0][j] == symbol &&
            this->board[1][j] == symbol &&
            this->board[2][j] == symbol)
            return true;
    }

    if (this->board[0][0] == symbol &&
        this->board[1][1] == symbol &&
        this->board[2][2] == symbol)
        return true;

    if (this->board[0][2] == symbol &&
        this->board[1][1] == symbol &&
        this->board[2][0] == symbol)
        return true;

    return false;
}
bool MemoryBoard::is_draw(const bgf::Player<char> &player) const
{
    return this->n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<char>>
MemoryBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (!played[i][j])
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}
