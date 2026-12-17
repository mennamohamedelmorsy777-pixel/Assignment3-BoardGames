
#ifndef FOUR_IN_ROW_H
#define FOUR_IN_ROW_H

#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <string>

namespace bgf {

    class FourInRowBoard : public Board<char> {
    public:
        FourInRowBoard();

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;

        std::vector<Move<char>> get_valid_moves(char symbol) const override;
    };

    class FourInRowAIPlayer : public Player<char> {
    private:
        const int SEARCH_DEPTH = 4;

        bool drop_piece(
            std::vector<std::vector<char>>& b,
            int col,
            char symbol
        ) const;

        bool winning_move(
            const std::vector<std::vector<char>>& b,
            char symbol
        ) const;

        int evaluate_window(
            const std::vector<char>& window,
            char aiSymbol,
            char opponentSymbol
        ) const;

        int evaluate_board(
            const std::vector<std::vector<char>>& b,
            char aiSymbol,
            char opponentSymbol
        ) const;

        int minimax(
            std::vector<std::vector<char>>& b,
            int depth,
            int alpha,
            int beta,
            bool maximizing,
            char aiSymbol,
            char opponentSymbol
        ) const;

    public:
        FourInRowAIPlayer(std::string name, char symbol);

        std::optional<Move<char>> choose_move() override;
    };

    class FourInRowUI : public ConsoleUI<char> {
    public:
        FourInRowUI();

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;

        std::optional<Move<char>> get_human_move(
            const Player<char>& player
        ) override;
    };

}

#endif

