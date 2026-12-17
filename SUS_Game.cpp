
#include "SUS_Game.h"
#include <iostream>
#include <cctype>
#include <limits>
#include <algorithm>

namespace bgf
{
    SUSBoard::SUSBoard() : Board<char>(3, 3, '-') {}


    int SUSBoard::count_SUS() const
    {
        int count = 0;

        for (int i = 0; i < 3; i++)
        {
            if (board[i][0] == 'S' &&
                board[i][1] == 'U' &&
                board[i][2] == 'S')
                count++;

            if (board[0][i] == 'S' &&
                board[1][i] == 'U' &&
                board[2][i] == 'S')
                count++;
        }

        if (board[0][0] == 'S' &&
            board[1][1] == 'U' &&
            board[2][2] == 'S')
            count++;

        if (board[0][2] == 'S' &&
            board[1][1] == 'U' &&
            board[2][0] == 'S')
            count++;

        return count;
    }


    int SUSBoard::get_score(char symbol) const
    {
        return (symbol == 'S') ? score_S : score_U;
    }


    bool SUSBoard::update_board(const Move<char>& move)
    {
        int x = move.get_x();
        int y = move.get_y();
        char symbol = move.get_symbol();

        if (!in_bounds(x, y))
            return false;

        if (board[x][y] != '-')
            return false;

        if (symbol != 'S' && symbol != 'U')
            return false;

        int before = count_SUS();

        board[x][y] = symbol;
        n_moves++;

        int after = count_SUS();
        int new_points = after - before;

        if (symbol == 'S')
            score_S += new_points;
        else
            score_U += new_points;

        return true;
    }


    bool SUSBoard::is_win(const Player<char>& player) const
    {
        if (n_moves != 9)
            return false;

        char symbol = player.get_symbol();
        char opponent = (symbol == 'S') ? 'U' : 'S';

        return get_score(symbol) > get_score(opponent);
    }


    bool SUSBoard::is_lose(const Player<char>& player) const
    {
        if (n_moves != 9)
            return false;

        char symbol = player.get_symbol();
        char opponent = (symbol == 'S') ? 'U' : 'S';

        return get_score(symbol) < get_score(opponent);
    }


    bool SUSBoard::is_draw(const Player<char>& player) const
    {
        return n_moves == 9 && score_S == score_U;
    }


    std::vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const
    {
        std::vector<Move<char>> moves;

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == '-')
                    moves.push_back(Move<char>(i, j, symbol));
            }
        }

        return moves;
    }


    // ================= AI =================

    SUSAIPlayer::SUSAIPlayer(std::string name, char symbol)
        : Player<char>(name, symbol, PlayerType::AI) {}


    int SUSAIPlayer::count_SUS(
        const std::vector<std::vector<char>>& b) const
    {
        int count = 0;

        for (int i = 0; i < 3; i++)
        {
            if (b[i][0] == 'S' && b[i][1] == 'U' && b[i][2] == 'S')
                count++;

            if (b[0][i] == 'S' && b[1][i] == 'U' && b[2][i] == 'S')
                count++;
        }

        if (b[0][0] == 'S' && b[1][1] == 'U' && b[2][2] == 'S')
            count++;

        if (b[0][2] == 'S' && b[1][1] == 'U' && b[2][0] == 'S')
            count++;

        return count;
    }


    int SUSAIPlayer::minimax(
        std::vector<std::vector<char>>& b,
        char currentSymbol,
        char aiSymbol,
        int scoreS,
        int scoreU,
        int depth,
        int alpha,
        int beta
    ) const
    {
        if (depth == 0)
        {
            if (aiSymbol == 'S')
                return scoreS - scoreU;

            return scoreU - scoreS;
        }

        bool maximizing = (currentSymbol == aiSymbol);

        int best = maximizing
            ? std::numeric_limits<int>::min()
            : std::numeric_limits<int>::max();

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (b[i][j] != '-')
                    continue;

                int before = count_SUS(b);

                b[i][j] = currentSymbol;

                int points = count_SUS(b) - before;

                int newScoreS = scoreS;
                int newScoreU = scoreU;

                if (currentSymbol == 'S')
                    newScoreS += points;
                else
                    newScoreU += points;

                char nextSymbol =
                    (currentSymbol == 'S') ? 'U' : 'S';

                int value = minimax(
                    b,
                    nextSymbol,
                    aiSymbol,
                    newScoreS,
                    newScoreU,
                    depth - 1,
                    alpha,
                    beta
                );

                b[i][j] = '-';

                if (maximizing)
                {
                    best = std::max(best, value);
                    alpha = std::max(alpha, best);
                }
                else
                {
                    best = std::min(best, value);
                    beta = std::min(beta, best);
                }

                if (beta <= alpha)
                    return best;
            }
        }

        return best;
    }


    std::optional<Move<char>> SUSAIPlayer::choose_move()
    {
        const SUSBoard* susBoard =
            dynamic_cast<const SUSBoard*>(this->get_board_ptr());

        if (!susBoard)
            return std::nullopt;

        std::vector<std::vector<char>> b =
            susBoard->get_board_matrix();

        auto moves = susBoard->get_valid_moves(this->symbol);
        std::cout << "AI " << this->symbol
            << " valid moves: " << moves.size() << '\n';

        if (moves.empty())
            return std::nullopt;

        int scoreS = susBoard->get_score('S');
        int scoreU = susBoard->get_score('U');

        int bestScore = std::numeric_limits<int>::min();

        std::optional<Move<char>> bestMove;

        for (const auto& move : moves)
        {
            int x = move.get_x();
            int y = move.get_y();

            int before = count_SUS(b);

            b[x][y] = this->symbol;

            int points = count_SUS(b) - before;

            int newScoreS = scoreS;
            int newScoreU = scoreU;

            if (this->symbol == 'S')
                newScoreS += points;
            else
                newScoreU += points;

            char opponent =
                (this->symbol == 'S') ? 'U' : 'S';

            int score = minimax(
                b,
                opponent,
                this->symbol,
                newScoreS,
                newScoreU,
                static_cast<int>(moves.size()) - 1,
                std::numeric_limits<int>::min(),
                std::numeric_limits<int>::max()
            );

            b[x][y] = '-';

            if (score > bestScore)
            {
                bestScore = score;
                bestMove = move;
            }
        }

        return bestMove;
    }


    // ================= UI =================

    SUSConsoleUI::SUSConsoleUI() : ConsoleUI<char>(3) {}


    std::array<std::shared_ptr<Player<char>>, 2>
        SUSConsoleUI::setup_players()
    {
        std::string name1 = prompt_player_name("Player 1");
        std::string name2 = prompt_player_name("Player 2");

        char symbol1;

        std::cout << name1 << ", choose your letter (S/U): ";

        while (true)
        {
            std::cin >> symbol1;

            if (symbol1 == 'S' || symbol1 == 's' ||
                symbol1 == 'U' || symbol1 == 'u')
            {
                symbol1 = std::toupper(symbol1);
                break;
            }

            std::cout << "Choose S or U: ";
        }

        char symbol2 = (symbol1 == 'S') ? 'U' : 'S';

        std::cout << name1 << " will play with " << symbol1 << '\n';
        std::cout << name2 << " will play with " << symbol2 << '\n';

        auto create_player = [](const std::string& name, char symbol,
            PlayerType type) -> std::shared_ptr<Player<char>>
            {
                if (type == PlayerType::AI)
                    return std::make_shared<SUSAIPlayer>(name, symbol);

                if (type == PlayerType::RANDOM)
                    return std::make_shared<RandomPlayer<char>>(name, symbol);

                return std::make_shared<Player<char>>(
                    name, symbol, PlayerType::HUMAN
                );
            };

        PlayerType type1 = prompt_player_type("Player 1");
        PlayerType type2 = prompt_player_type("Player 2");

        auto player1 = create_player(name1, symbol1, type1);
        auto player2 = create_player(name2, symbol2, type2);

        return { player1, player2 };
    }


    std::optional<Move<char>>
        SUSConsoleUI::get_human_move(const Player<char>& player)
    {
        int row, col;

        std::cout << player.get_name()
            << " (" << player.get_symbol() << ")"
            << ", enter row and column: ";

        while (!(std::cin >> row >> col))
        {
            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Enter valid numbers: ";
        }

        return Move<char>(row, col, player.get_symbol());
    }
}
