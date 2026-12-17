#pragma once 

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
namespace bgf 
{
 class DiamondGameBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool is_valid_diamond_cell(int x, int y) const;
    bool has_line_in_direction(char sym, int dx, int dy, int target_len) const;

public:
    DiamondGameBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override ;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
 };
   
// class DiamondGamePlayer : public Player<char> {
// public:
//     DiamondGamePlayer(std::string name, char symbol);
//     std::optional<Move<char>> choose_move() override;
// };

class DiamondGameUI : public ConsoleUI<char> {
public:
    DiamondGameUI(int width = 5);
    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};
class DiamondGamePlayer : public Player<char> {
public:
    DiamondGamePlayer(std::string name, char symbol, bool smart_ai = true);
    std::optional<Move<char>> choose_move() override;

private:
    bool is_smart;
};

}