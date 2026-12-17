#pragma once
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <optional>
#include <array>
#include <unordered_set>
#include <string>

namespace bgf
{
    class WordTicTacToeBoard : public Board<char>
    {
        private:
        static constexpr int Grid_Size= 3; 
        static constexpr int Max_Moves = 9;
        static constexpr char Blank= ' ';
        std::unordered_set<std::string> dictionary;
        mutable std::string last_formed_word ;
        int last_mover_index = -1;
         void load_dictionary(const std::string& primary_path);
         bool has_valid_three_letter_word(std::string* out_word = nullptr) const;
         static char normalize_letter(char c);
        public:
        explicit WordTicTacToeBoard(const std::string& dict_path = "dic.txt");
        bool update_board(const Move<char>& move) override; 
        bool undo_move(const Move<char>& move) override; 
        bool is_win(const Player<char>& player) const override; 
        bool is_draw(const Player<char>& player) const override; 
        bool game_is_over(const Player<char>& player) const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
        std::string get_last_formed_word() const
        {
            return last_formed_word;
        }
    };
    class WordConsoleUI : public ConsoleUI<char>
    {
      public:
    explicit WordConsoleUI(int width=3): ConsoleUI<char>(width){}  
    std::array<std::shared_ptr<Player<char>>,2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;  
    };
   class WordSmartAI : public Player<char>
{
private:
    int max_depth;

    int evaluate_board(const WordTicTacToeBoard& board, int depth) const;
    int minimax(WordTicTacToeBoard& board, int depth, bool is_maximizing, char ai_sym, char opp_sym);

public:
    WordSmartAI(std::string name, char symbol, int depth = 2);
    std::optional<Move<char>> choose_move() override;
};
class WordRandomAI : public Player<char>
{
public:
    WordRandomAI(std::string name, char symbol);
    std::optional<Move<char>> choose_move() override;
};
}