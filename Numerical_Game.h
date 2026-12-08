
#pragma once
#include "BoardGame_Framework.h"
namespace bgf {

class NumericalBoard : public Board<int>
{
private:
    static constexpr int BLANK = 0;
    bool used[10] = { false };

public:
    NumericalBoard();

    bool update_board(const Move<int>& move) override;
    bool undo_move(const Move<int>& move) override;
    bool is_win(const Player<int>& player) const override;
    bool is_draw(const Player<int>& player) const override;

    std::vector<Move<int>> get_valid_moves(int number) const override;
};

class NumericalConsoleUI : public ConsoleUI<int>
{
public:
    explicit NumericalConsoleUI(int width = 3)
        : ConsoleUI<int>(width) {}

    std::array<std::shared_ptr<Player<int>>, 2>
        setup_players() override;

    std::optional<Move<int>>
        get_human_move(const Player<int>& player) override;
};

}
