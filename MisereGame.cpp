#include "MisereGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace bgf {

MisereGameBoard::MisereGameBoard()
    : Board<char>(3, 3, BLANK) {}

bool MisereGameBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MisereGameBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MisereGameBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

bool MisereGameBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MisereGameBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> MisereGameBoard::clone() const {
    return std::make_unique<MisereGameBoard>(*this);
}

std::vector<bgf::Move<char>> MisereGameBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

MisereGamePlayer::MisereGamePlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}



std::optional<Move<char>> MisereGamePlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;



    char opp = (this->symbol == 'X') ? 'O' : 'X';
    Player<char> opp_player("Opponent", opp, PlayerType::HUMAN);

    for (const auto& move : moves) {
        auto sim = board->clone();
        if (!sim || !sim->update_board(move)) {
            continue;
        }
        if (!sim->is_lose(*this)) {
            return move;
        }
    }

    return moves.front();
}

std::optional<Move<char>> MisereGamePlayer::choose_move() {
    const Board<char>* board = this->get_board_ptr();
    if (!board) {
        return std::nullopt;
    }

    std::vector<Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) {
        return std::nullopt;
    }

    char opp = (this->symbol == 'X') ? 'O' : 'X';
    Player<char> opp_player("Opponent", opp, PlayerType::HUMAN);

    for (const auto& move : moves) {
        auto sim = board->clone();
        if (!sim || !sim->update_board(move)) {
            continue;
        }
        if (!sim->is_lose(*this)) {
            return move;
        }
    }

    return moves.front();
}

}

























