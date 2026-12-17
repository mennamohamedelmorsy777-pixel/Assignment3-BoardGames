#include "Word_TicTacToe_Game.h"
#include <cctype>
#include <fstream>  
#include <iostream>
#include <sstream>
#include <limits>
#include <cstdlib>
#include <ctime>

namespace bgf
{
   char WordTicTacToeBoard::normalize_letter(char c)
   {
    unsigned char uc = static_cast<unsigned char> (c);
    if(std::isalpha(uc))
    { 
        return static_cast<char>(std::toupper(uc));
    } 
    return '\0';
   }
   void WordTicTacToeBoard::load_dictionary(const std::string& primary_path )
   { 
    dictionary.clear();
    auto read_from_file = [&](const std::string& path)->bool 
    {
        std::ifstream file(path);
        if(!file.is_open())
        {
            return false;
        }
        std::string token;
        while(file >> token)
        {
            if(token.size() == 3 &&
                std::isalpha (static_cast<unsigned char>(token[0])) &&
                std::isalpha (static_cast<unsigned char>(token[1])) &&
                std::isalpha (static_cast<unsigned char>(token[2]))
              )
              {
                std::string upper;
                upper.reserve(3);
                for(char ch : token)
                { 
                    upper.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
                }
                dictionary.insert(upper);
              }
        }
         return !dictionary.empty();
    };
    if(read_from_file(primary_path ))
   {
    return;
   }
   }
    WordTicTacToeBoard:: WordTicTacToeBoard(const std::string& dict_path):Board<char>(Grid_Size , Grid_Size, Blank)
    {
        load_dictionary(dict_path);
    }
    bool WordTicTacToeBoard::has_valid_three_letter_word(std::string* out_word) const
    {
        auto check_line =[&](char a, char b ,char c) -> bool 
        {
            if(a == Blank || b == Blank || c == Blank)
            {
              return false; 
            }
        std::string word;
        word.push_back(a);
        word.push_back(b);
        word.push_back(c);
        if(dictionary.find(word) != dictionary.end())
        {
            if(out_word)
            {
                *out_word=word;
            }
            return true;
        }
        return false;
    };
    for (int i = 0; i < Grid_Size; ++i) {
            if (check_line(board[i][0], board[i][1], board[i][2])) {
                return true;
            }
        }

        for (int j = 0; j < Grid_Size; ++j) {
            if (check_line(board[0][j], board[1][j], board[2][j])) {
                return true;
            }
        }

        if (check_line(board[0][0], board[1][1], board[2][2])) {
            return true;
        }
        if (check_line(board[0][2], board[1][1], board[2][0])) {
            return true;
        }

        return false;
    }

    bool WordTicTacToeBoard::update_board(const Move<char>& move) {
        if (n_moves >= Max_Moves) {
            return false;
        }

        int x = move.get_x();
        int y = move.get_y();
        char letter = normalize_letter(move.get_symbol());

        if (letter == '\0') {
            return false;
        }
        if (!in_bounds(x, y) || board[x][y] != Blank) {
            return false;
        }

        board[x][y] = letter;
        ++n_moves;
        return true;
    }

    bool WordTicTacToeBoard::undo_move(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x, y) || board[x][y] == Blank) {
            return false;
        }
        board[x][y] = Blank;
        --n_moves;
        last_formed_word.clear();
        return true;
    }

    bool WordTicTacToeBoard::is_win(const Player<char>& player) const {
        (void)player;
        std::string formed;
        if (has_valid_three_letter_word(&formed)) {
            last_formed_word = formed;
            return true;
        }
        return false;
    }

    bool WordTicTacToeBoard::is_draw(const Player<char>& player) const {
        if (is_win(player)) {
            return false;
        }
        return n_moves >= Max_Moves;
    }

    bool WordTicTacToeBoard::game_is_over(const Player<char>& player) const {
        return is_win(player) || is_draw(player);
    }

    std::vector<Move<char>> WordTicTacToeBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> valid_moves;
        char letter = normalize_letter(symbol);
        if (n_moves >= Max_Moves || letter == '\0') {
            return valid_moves;
        }
        for (int i = 0; i < Grid_Size; ++i) {
            for (int j = 0; j < Grid_Size; ++j) {
                if (board[i][j] == Blank) {
                    valid_moves.emplace_back(i, j, letter);
                }
            }
        }
        return valid_moves;
    }

  std::array<std::shared_ptr<Player<char>>, 2> WordConsoleUI::setup_players() {
        auto create_player = [&](const std::string& label, char symbol) -> std::shared_ptr<Player<char>> {
            const std::string name = prompt_player_name(label);

            display_message(
                "Choose " + label + " type:\n"
                "1. Human\n"
                "2. Random computer\n"
                "3. Smart AI"
            );
            int choice = 1;
            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                choice = 1;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (choice == 2) {
                return std::make_shared<WordRandomAI>(name, symbol);
            }
            if (choice == 3) {
                return std::make_shared<WordSmartAI>(name, symbol, 2);
            }
            return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
        };

        auto p1 = create_player("Player 1", 'A');
        auto p2 = create_player("Player 2", 'B');
        return { p1, p2 };
    }

    std::optional<Move<char>> WordConsoleUI::get_human_move(const Player<char>& player) {
        display_message(
            player.get_name() + " - enter row (0-2), col (0-2), and letter (A-Z):"
        );

        int row, col;
        char ch;
        if (!(std::cin >> row >> col >> ch)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        if (row < 0 || row >= 3 || col < 0 || col >= 3) {
            return std::nullopt;
        }

        if (!std::isalpha(static_cast<unsigned char>(ch))) {
            return std::nullopt;
        }

        char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        return Move<char>(row, col, upper);
    }
WordSmartAI::WordSmartAI(std::string name, char symbol, int depth)
    : Player<char>(std::move(name), symbol, PlayerType::AI), max_depth(depth)
{
}

int WordSmartAI::evaluate_board(const WordTicTacToeBoard& board, int depth) const
{
    int score = 0;

    if (board.in_bounds(1, 1) && board.get_cell(1, 1) != ' ')
    {
        score += 25;
    }

    const int corners[4][2] = {{0, 0}, {0, 2}, {2, 0}, {2, 2}};
    for (int i = 0; i < 4; ++i)
    {
        int r = corners[i][0];
        int c = corners[i][1];
        if (board.in_bounds(r, c) && board.get_cell(r, c) != ' ')
        {
            score += 10;
        }
    }

    return score + depth * 5;
}

int WordSmartAI::minimax(WordTicTacToeBoard& board, int depth, bool is_maximizing, char ai_sym, char opp_sym)
{
    int total_cells = board.get_rows() * board.get_columns();
    if (depth == 0 || board.get_n_moves() >= total_cells)
    {
        return evaluate_board(board, depth);
    }

    std::vector<Move<char>> moves;
    for (int r = 0; r < board.get_rows(); ++r)
    {
        for (int c = 0; c < board.get_columns(); ++c)
        {
            if (board.get_cell(r, c) != ' ')
            {
                continue;
            }
            for (char ch = 'A'; ch <= 'Z'; ++ch)
            {
                Move<char> mv(r, c, ch);
                if (board.update_board(mv))
                {
                    moves.push_back(mv);
                    board.undo_move(mv);
                }
            }
        }
    }

    if (moves.empty())
    {
        return evaluate_board(board, depth);
    }

    if (is_maximizing)
    {
        int best = -1000000;
        for (const auto& mv : moves)
        {
            if (!board.update_board(mv)) continue;
            int val = board.is_win(*this)
                          ? (10000 + depth * 50)
                          : minimax(board, depth - 1, false, ai_sym, opp_sym);
            board.undo_move(mv);
            if (val > best) best = val;
        }
        return best;
    }
    else
    {
        int best = 1000000;
        for (const auto& mv : moves)
        {
            if (!board.update_board(mv)) continue;
            int val = board.is_win(*this)
                          ? (-10000 - depth * 50)
                          : minimax(board, depth - 1, true, ai_sym, opp_sym);
            board.undo_move(mv);
            if (val < best) best = val;
        }
        return best;
    }
}

std::optional<Move<char>> WordSmartAI::choose_move()
{
    const Board<char>* base_ptr = this->get_board_ptr();
    auto* board = dynamic_cast<WordTicTacToeBoard*>(const_cast<Board<char>*>(base_ptr));
    if (!board)
    {
        return std::nullopt;
    }

    if (board->get_n_moves() == 0)
    {
        return Move<char>(1, 1, 'S');
    }

    char ai_sym = this->get_symbol();
    char opp_sym = (ai_sym == 'A') ? 'B' : 'A';

    int best_score = -100000000;
    std::optional<Move<char>> best_move = std::nullopt;

    for (int r = 0; r < board->get_rows(); ++r)
    {
        for (int c = 0; c < board->get_columns(); ++c)
        {
            if (board->get_cell(r, c) != ' ')
            {
                continue;
            }
            for (char ch = 'A'; ch <= 'Z'; ++ch)
            {
                Move<char> mv(r, c, ch);
                if (!board->update_board(mv)) continue;

                if (board->is_win(*this))
                {
                    board->undo_move(mv);
                    return mv;
                }

                int score = minimax(*board, (max_depth > 2 ? 2 : max_depth), false, ai_sym, opp_sym);
                board->undo_move(mv);

                if (score > best_score)
                {
                    best_score = score;
                    best_move = mv;
                }
            }
        }
    }

    return best_move;
}
WordRandomAI::WordRandomAI(std::string name, char symbol)
    : Player<char>(std::move(name), symbol, PlayerType::AI)
{
}

std::optional<Move<char>> WordRandomAI::choose_move()
{
    const Board<char>* base_ptr = this->get_board_ptr();
    auto* board = dynamic_cast<WordTicTacToeBoard*>(const_cast<Board<char>*>(base_ptr));
    if (!board)
    {
        return std::nullopt;
    }

    std::vector<Move<char>> moves;
    for (int r = 0; r < board->get_rows(); ++r)
    {
        for (int c = 0; c < board->get_columns(); ++c)
        {
            if (board->get_cell(r, c) != ' ')
            {
                continue;
            }
            for (char ch = 'A'; ch <= 'Z'; ++ch)
            {
                Move<char> mv(r, c, ch);
                if (board->update_board(mv))
                {
                    moves.push_back(mv);
                    board->undo_move(mv);
                }
            }
        }
    }

    if (moves.empty())
    {
        return std::nullopt;
    }

    static bool seeded = false;
    if (!seeded)
    {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }

    int idx = std::rand() % static_cast<int>(moves.size());
    return moves[idx];
}
}
