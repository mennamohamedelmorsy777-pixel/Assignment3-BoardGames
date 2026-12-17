
#include "FourInRow.h"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

namespace bgf {

    // ------> BOARD 

    FourInRowBoard::FourInRowBoard()
        : Board<char>(6, 7, '-') {
    }

    bool FourInRowBoard::update_board(const Move<char>& move) {
        int col = move.get_y();

        if (col < 0 || col >= 7)
            return false;

        if (board[0][col] != '-')
            return false;

        for (int row = 5; row >= 0; row--) {
            if (board[row][col] == '-') {
                board[row][col] = move.get_symbol();
                n_moves++;
                return true;
            }
        }

        return false;
    }

    bool FourInRowBoard::is_win(const Player<char>& player) const {
        char symbol = player.get_symbol();

        int dx[] = { 0, 1, 1, 1 };
        int dy[] = { 1, 0, 1, -1 };

        for (int r = 0; r < 6; r++) {
            for (int c = 0; c < 7; c++) {

                if (board[r][c] != symbol)
                    continue;

                for (int d = 0; d < 4; d++) {
                    int count = 1;

                    for (int k = 1; k < 4; k++) {
                        int x = r + dx[d] * k;
                        int y = c + dy[d] * k;

                        if (x < 0 || x >= 6 || y < 0 || y >= 7)
                            break;

                        if (board[x][y] == symbol)
                            count++;
                        else
                            break;
                    }

                    if (count == 4)
                        return true;
                }
            }
        }

        return false;
    }

    bool FourInRowBoard::is_draw(const Player<char>& player) const {
        return n_moves == 42 && !is_win(player);
    }

    vector<Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
        vector<Move<char>> moves;

        for (int col = 0; col < 7; col++) {
            if (board[0][col] == '-') {
                moves.push_back(Move<char>(0, col, symbol));
            }
        }

        return moves;
    }


    // ----> AI PLAYER 

    FourInRowAIPlayer::FourInRowAIPlayer(string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {
    }

    bool FourInRowAIPlayer::drop_piece(
        vector<vector<char>>& b,
        int col,
        char symbol
    ) const {

        if (col < 0 || col >= 7 || b[0][col] != '-')
            return false;

        for (int row = 5; row >= 0; row--) {
            if (b[row][col] == '-') {
                b[row][col] = symbol;
                return true;
            }
        }

        return false;
    }

    bool FourInRowAIPlayer::winning_move(
        const vector<vector<char>>& b,
        char symbol
    ) const {

        int dx[] = { 0, 1, 1, 1 };
        int dy[] = { 1, 0, 1, -1 };

        for (int r = 0; r < 6; r++) {
            for (int c = 0; c < 7; c++) {

                if (b[r][c] != symbol)
                    continue;

                for (int d = 0; d < 4; d++) {
                    int count = 1;

                    for (int k = 1; k < 4; k++) {
                        int x = r + dx[d] * k;
                        int y = c + dy[d] * k;

                        if (x < 0 || x >= 6 || y < 0 || y >= 7)
                            break;

                        if (b[x][y] == symbol)
                            count++;
                        else
                            break;
                    }

                    if (count == 4)
                        return true;
                }
            }
        }

        return false;
    }

    int FourInRowAIPlayer::evaluate_window(
        const vector<char>& window,
        char aiSymbol,
        char opponentSymbol
    ) const {

        int aiCount = 0;
        int opponentCount = 0;
        int emptyCount = 0;

        for (char cell : window) {
            if (cell == aiSymbol)
                aiCount++;
            else if (cell == opponentSymbol)
                opponentCount++;
            else
                emptyCount++;
        }

        int score = 0;

        if (aiCount == 3 && emptyCount == 1)
            score += 100;

        else if (aiCount == 2 && emptyCount == 2)
            score += 10;

        if (opponentCount == 3 && emptyCount == 1)
            score -= 120;

        else if (opponentCount == 2 && emptyCount == 2)
            score -= 10;

        return score;
    }

    int FourInRowAIPlayer::evaluate_board(
        const vector<vector<char>>& b,
        char aiSymbol,
        char opponentSymbol
    ) const {

        int score = 0;

        // Prefer the center column
        for (int r = 0; r < 6; r++) {
            if (b[r][3] == aiSymbol)
                score += 3;
        }

        vector<char> window;

        // Horizontal windows
        for (int r = 0; r < 6; r++) {
            for (int c = 0; c < 4; c++) {

                window.clear();

                for (int k = 0; k < 4; k++)
                    window.push_back(b[r][c + k]);

                score += evaluate_window(window, aiSymbol, opponentSymbol);
            }
        }

        // Vertical windows
        for (int c = 0; c < 7; c++) {
            for (int r = 0; r < 3; r++) {

                window.clear();

                for (int k = 0; k < 4; k++)
                    window.push_back(b[r + k][c]);

                score += evaluate_window(window, aiSymbol, opponentSymbol);
            }
        }

        // Diagonal down-right
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 4; c++) {

                window.clear();

                for (int k = 0; k < 4; k++)
                    window.push_back(b[r + k][c + k]);

                score += evaluate_window(window, aiSymbol, opponentSymbol);
            }
        }

        // Diagonal down-left
        for (int r = 0; r < 3; r++) {
            for (int c = 3; c < 7; c++) {

                window.clear();

                for (int k = 0; k < 4; k++)
                    window.push_back(b[r + k][c - k]);

                score += evaluate_window(window, aiSymbol, opponentSymbol);
            }
        }

        return score;
    }

    int FourInRowAIPlayer::minimax(
        vector<vector<char>>& b,
        int depth,
        int alpha,
        int beta,
        bool maximizing,
        char aiSymbol,
        char opponentSymbol
    ) const {

        if (winning_move(b, aiSymbol))
            return 1000000 + depth;

        if (winning_move(b, opponentSymbol))
            return -1000000 - depth;

        vector<int> validColumns;

        int order[] = { 3, 2, 4, 1, 5, 0, 6 };

        for (int col : order) {
            if (b[0][col] == '-')
                validColumns.push_back(col);
        }

        if (depth == 0 || validColumns.empty())
            return evaluate_board(b, aiSymbol, opponentSymbol);

        if (maximizing) {

            int bestScore = numeric_limits<int>::min();

            for (int col : validColumns) {

                vector<vector<char>> temp = b;

                drop_piece(temp, col, aiSymbol);

                int score = minimax(
                    temp,
                    depth - 1,
                    alpha,
                    beta,
                    false,
                    aiSymbol,
                    opponentSymbol
                );

                bestScore = max(bestScore, score);
                alpha = max(alpha, bestScore);

                if (beta <= alpha)
                    break;
            }

            return bestScore;
        }

        else {

            int bestScore = numeric_limits<int>::max();

            for (int col : validColumns) {

                vector<vector<char>> temp = b;

                drop_piece(temp, col, opponentSymbol);

                int score = minimax(
                    temp,
                    depth - 1,
                    alpha,
                    beta,
                    true,
                    aiSymbol,
                    opponentSymbol
                );

                bestScore = min(bestScore, score);
                beta = min(beta, bestScore);

                if (beta <= alpha)
                    break;
            }

            return bestScore;
        }
    }

    optional<Move<char>> FourInRowAIPlayer::choose_move() {

        const Board<char>* currentBoard = this->get_board_ptr();

        if (currentBoard == nullptr)
            return nullopt;

        vector<vector<char>> current =
            currentBoard->get_board_matrix();

        char aiSymbol = this->get_symbol();
        char opponentSymbol = (aiSymbol == 'X') ? 'O' : 'X';

        int bestScore = numeric_limits<int>::min();
        int bestColumn = -1;

        int order[] = { 3, 2, 4, 1, 5, 0, 6 };

        for (int col : order) {

            if (current[0][col] != '-')
                continue;

            vector<vector<char>> temp = current;

            drop_piece(temp, col, aiSymbol);

            int score = minimax(
                temp,
                SEARCH_DEPTH - 1,
                numeric_limits<int>::min(),
                numeric_limits<int>::max(),
                false,
                aiSymbol,
                opponentSymbol
            );

            if (score > bestScore) {
                bestScore = score;
                bestColumn = col;
            }
        }

        if (bestColumn == -1)
            return nullopt;

        return Move<char>(0, bestColumn, aiSymbol);
    }


    // ---> Console UI

    FourInRowUI::FourInRowUI()
        : ConsoleUI<char>(3) {
    }

    array<shared_ptr<Player<char>>, 2>
        FourInRowUI::setup_players() {

        string name1 = prompt_player_name("Player 1");
        PlayerType type1 = prompt_player_type("Player 1");

        string name2 = prompt_player_name("Player 2");
        PlayerType type2 = prompt_player_type("Player 2");

        shared_ptr<Player<char>> p1;
        shared_ptr<Player<char>> p2;

        if (type1 == PlayerType::AI)
            p1 = make_shared<FourInRowAIPlayer>(name1, 'X');

        else if (type1 == PlayerType::RANDOM)
            p1 = make_shared<RandomPlayer<char>>(name1, 'X');

        else
            p1 = make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN);


        if (type2 == PlayerType::AI)
            p2 = make_shared<FourInRowAIPlayer>(name2, 'O');

        else if (type2 == PlayerType::RANDOM)
            p2 = make_shared<RandomPlayer<char>>(name2, 'O');

        else
            p2 = make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN);

        return { p1, p2 };
    }

    optional<Move<char>> FourInRowUI::get_human_move(
        const Player<char>& player
    ) {

        int col;

        cout << player.get_name()
            << " (" << player.get_symbol()
            << "), choose column (0-6): ";

        if (!(cin >> col)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nullopt;
        }

        if (col < 0 || col > 6) {
            cout << "Invalid column. Choose from 0 to 6.\n";
            return nullopt;
        }

        return Move<char>(0, col, player.get_symbol());
    }

}
