#pragma once
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <optional>
#include <array>

namespace bgf
{
class FiveByFiveTicTacToeBoard : public Board<char>
{
private:
static constexpr int Grid_Size= 5; 
static constexpr int Max_Move= 24;
static constexpr char Blank= ' ';
int count_three_in_a_row(char symbol) const;
public:
FiveByFiveTicTacToeBoard();
bool update_board(const Move<char>& move) override; 
bool undo_move(const Move<char>& move) override; 
bool is_win(const Player<char>& player) const override; 
bool is_lose(const Player<char>& player) const override;
bool is_draw(const Player<char>& player) const override; 
bool game_is_over(const Player<char>& player) const override; 
int get_score(char symbol) const;
std::vector<Move<char>> get_valid_moves(char symbol) const override;
};
class FiveByFiveConsoleUI : public ConsoleUI<char>
{
public:
explicit FiveByFiveConsoleUI(int width=5): ConsoleUI<char>(width){} 
std::array<std::shared_ptr<Player<char>>,2> setup_players() override;
std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};
class FiveByFiveSmartAI : public Player<char>
{
private:
    int max_depth;

    int evaluate_board(const FiveByFiveTicTacToeBoard& board, char ai_sym, char opp_sym, int depth) const;
    int minimax(FiveByFiveTicTacToeBoard& board, int depth, bool is_maximizing, char ai_sym, char opp_sym);

public:
    FiveByFiveSmartAI(std::string name, char symbol, int depth = 2);
    std::optional<Move<char>> choose_move() override;
};
}