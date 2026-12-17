
#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <string>

namespace bgf
{
    class SUSBoard : public Board<char>
    {
    private:
        int score_S = 0;
        int score_U = 0;

        int count_SUS() const;

    public:
        SUSBoard();

        bool update_board(const Move<char>& move) override;

        bool is_win(const Player<char>& player) const override;

        bool is_lose(const Player<char>& player) const override;

        bool is_draw(const Player<char>& player) const override;

        int get_score(char symbol) const;

        std::vector<Move<char>> get_valid_moves(char symbol) const override;
    };


    class SUSAIPlayer : public Player<char>
    {
    private:
        int count_SUS(const std::vector<std::vector<char>>& b) const;

        int minimax(
            std::vector<std::vector<char>>& b,
            char currentSymbol,
            char aiSymbol,
            int scoreS,
            int scoreU,
            int depth,
            int alpha,
            int beta
        ) const;

    public:
        SUSAIPlayer(std::string name, char symbol);

        std::optional<Move<char>> choose_move() override;
    };


    class SUSConsoleUI : public ConsoleUI<char>
    {
    public:
        SUSConsoleUI();

        std::array<std::shared_ptr<Player<char>>, 2>
            setup_players() override;

        std::optional<Move<char>>
            get_human_move(const Player<char>& player) override;
    };
}

