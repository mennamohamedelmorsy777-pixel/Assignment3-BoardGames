#include "DiamondGame.h"
#include <cstdlib>
#include <array>
#include <utility>
#include <cstdlib>
#include <ctime>

namespace bgf {

   bool DiamondGameBoard::is_valid_diamond_cell(int x, int y) const {
        if (x < 0 || x >= 5 || y < 0 || y >= 5) {
            return false;
        }
        return (std::abs(x - 2) + std::abs(y - 2)) <= 2;
    }

    DiamondGameBoard::DiamondGameBoard()
        : Board<char>(5, 5, BLANK) {
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (!is_valid_diamond_cell(i, j)) {
                    board[i][j] = '#';
                }
            }
        }
    }

    bool DiamondGameBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!is_valid_diamond_cell(x, y) || board[x][y] != BLANK) {
            return false;
        }

        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    bool DiamondGameBoard::undo_move(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        if (!is_valid_diamond_cell(x, y) || board[x][y] == BLANK) {
            return false;
        }

        board[x][y] = BLANK;
        --n_moves;
        return true;
    }

   bool DiamondGameBoard::has_line_in_direction(char sym, int dx, int dy, int target_len) const {
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                int count = 0;
                for (int step = 0; step < target_len; ++step) {
                    int nr = r + step * dx;
                    int nc = c + step * dy;
                    if (!is_valid_diamond_cell(nr, nc) || board[nr][nc] != sym) {
                        break;
                    }
                    ++count;
                }
                if (count == target_len) {
                    return true;
                }
            }
        }
        return false;
    }

    bool DiamondGameBoard::is_win(const bgf::Player<char>& player) const {
        char s = player.get_symbol();

        const std::array<std::pair<int, int>, 4> directions = {{
            {0, 1},   // Horizontal
            {1, 0},   // Vertical
            {1, 1},   // Main Diagonal
            {1, -1}   // Anti-Diagonal
        }};

        std::array<bool, 4> has3{};
        std::array<bool, 4> has4{};

        for (int d = 0; d < 4; ++d) {
            has3[d] = has_line_in_direction(s, directions[d].first, directions[d].second, 3);
            has4[d] = has_line_in_direction(s, directions[d].first, directions[d].second, 4);
        }

        for (int d3 = 0; d3 < 4; ++d3) {
            for (int d4 = 0; d4 < 4; ++d4) {
                if (d3 != d4 && has3[d3] && has4[d4]) {
                    return true;
                }
            }
        }

        return false;
    }

    bool DiamondGameBoard::is_lose(const bgf::Player<char>& player) const {
        return false;
    }

    bool DiamondGameBoard::is_draw(const bgf::Player<char>& player) const {
        return (n_moves == 13 && !is_win(player));
    }

    std::unique_ptr<bgf::Board<char>> DiamondGameBoard::clone() const {
        return std::make_unique<DiamondGameBoard>(*this);
    }

    std::vector<bgf::Move<char>> DiamondGameBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (is_valid_diamond_cell(i, j) && board[i][j] == BLANK) {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }
        return moves;
    }

DiamondGamePlayer::DiamondGamePlayer(std::string name, char symbol, bool smart_ai)
        : Player<char>(name, symbol, PlayerType::AI), is_smart(smart_ai) {}

    std::optional<Move<char>> DiamondGamePlayer::choose_move() {
        const Board<char>* board = this->get_board_ptr();
        if (!board) {
            return std::nullopt;
        }

        std::vector<Move<char>> moves = board->get_valid_moves(this->symbol);
        if (moves.empty()) {
            return std::nullopt;
        }

        if (!is_smart) {
            int idx = std::rand() % static_cast<int>(moves.size());
            return moves[idx];
        }

        char opp = (this->symbol == 'X') ? 'O' : 'X';
        Player<char> opp_player("Opponent", opp, PlayerType::HUMAN);

        for (const auto& move : moves) {
            auto sim = board->clone();
            if (sim && sim->update_board(move) && sim->is_win(*this)) {
                return move;
            }
        }

        for (const auto& move : moves) {
            auto sim = board->clone();
            Move<char> opp_move(move.get_x(), move.get_y(), opp);
            if (sim && sim->update_board(opp_move) && sim->is_win(opp_player)) {
                return move;
            }
        }

        for (const auto& move : moves) {
            if (move.get_x() == 2 && move.get_y() == 2) {
                return move;
            }
        }

        return moves.front();
    }

    std::array<std::shared_ptr<Player<char>>, 2> DiamondGameUI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        std::array<char, 2> symbols = {'X', 'O'};

        for (int i = 0; i < 2; ++i) {
            std::string name;
            int choice = 1;

            std::cout << "Enter Player " << (i + 1) << " name: ";
            std::cin >> name;
            std::cout << "Choose type for " << name << " (1: Human, 2: Random AI, 3: Smart AI): ";
            std::cin >> choice;

            if (choice == 2) {
                players[i] = std::make_shared<DiamondGamePlayer>(name, symbols[i], false);
            } else if (choice == 3) {
                players[i] = std::make_shared<DiamondGamePlayer>(name, symbols[i], true);
            } else {
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
            }
        }

        return players;
    }






    //m
    DiamondGameUI::DiamondGameUI(int width)
        : ConsoleUI<char>(width) {}

    std::optional<Move<char>> DiamondGameUI::get_human_move(const Player<char>& player) {
        int x, y;
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
                  << "), enter x and y (0 to 4): ";

        while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
        }

        return Move<char>(x, y, player.get_symbol());
    }

}