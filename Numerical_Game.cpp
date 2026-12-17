#include "Numerical_Game.h"
#include <limits>

namespace bgf
{

    NumericalBoard::NumericalBoard()
        : Board<int>(3, 3, BLANK) {}

    bool NumericalBoard::update_board(const Move<int> &move)
    {
        int x = move.get_x();
        int y = move.get_y();
        int number = move.get_symbol();

        if (number < 1 || number > 9)
            return false;

        if (!in_bounds(x, y) || board[x][y] != BLANK)
            return false;

        if (used[number])
            return false;

        board[x][y] = number;
        used[number] = true;
        ++n_moves;

        return true;
    }

    bool NumericalBoard::undo_move(const Move<int> &move)
    {
        int x = move.get_x();
        int y = move.get_y();
        int number = move.get_symbol();

        if (number < 1 || number > 9)
            return false;

        if (!in_bounds(x, y) || board[x][y] != number)
            return false;

        if (!used[number])
            return false;

        board[x][y] = BLANK;
        used[number] = false;
        --n_moves;

        return true;
    }

    bool NumericalBoard::is_win(const Player<int> &player) const
    {
        auto check_line = [](int a, int b, int c) -> bool
        {
            return (a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15));
        };

        for (int i = 0; i < 3; ++i)
        {
            if (check_line(board[i][0], board[i][1], board[i][2]))
                return true;

            if (check_line(board[0][i], board[1][i], board[2][i]))
                return true;
        }

        if (check_line(board[0][0], board[1][1], board[2][2]) ||
            check_line(board[0][2], board[1][1], board[2][0]))
            return true;

        return false;
    }

    bool NumericalBoard::is_draw(const Player<int> &player) const
    {
        return (n_moves == 9 && !is_win(player));
    }

    std::vector<Move<int>> NumericalBoard::get_valid_moves(int number) const
    {
        std::vector<Move<int>> valid_moves;

        int start_num = (number % 2 != 0) ? 1 : 2;

        for (int num = start_num; num <= 9; num += 2)
        {
            if (!used[num])
            {
                for (int i = 0; i < 3; ++i)
                {
                    for (int j = 0; j < 3; ++j)
                    {
                        if (board[i][j] == BLANK)
                        {
                            valid_moves.emplace_back(i, j, num);
                        }
                    }
                }
            }
        }

        return valid_moves;
    }

    // std::array<std::shared_ptr<Player<int>>, 2>
    // NumericalConsoleUI::setup_players()
    // {
    //     const std::string name1 =
    //         prompt_player_name("Player 1 (Odd numbers)");

    //     auto p1 = std::make_shared<Player<int>>(
    //         name1, 1, PlayerType::HUMAN);

    //     const std::string name2 =
    //         prompt_player_name("Player 2 (Even numbers)");

    //     auto p2 = std::make_shared<Player<int>>(
    //         name2, 2, PlayerType::HUMAN);

    //     return { p1, p2 };
    // }
    std::array<std::shared_ptr<bgf::Player<int>>, 2>
    NumericalConsoleUI::setup_players()
    {
        std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
        for (int i = 0; i < 2; i++)
        {
            int symbol = (i == 0) ? 1 : 2;
            std::cout << "player" << (i + 1) << (symbol == 1) ? "Odd" : "Even\n";
            std::cout << "1-Human\n";
            std::cout << "2-Random\n";
            std::cout << "Choose Player Type: ";

            int choice;

            while (true)
            {
                std::cout << "Choose Player Type: ";

                if (std::cin >> choice && (choice == 1 || choice == 2))
                {
                    break;
                }

                std::cout << "Invalid Choice! Please enter 1 or 2.\n";

                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');
            }

        if (choice == 1)
            {
                std::string name = prompt_player_name("player");
                players[i] = std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
            }

            else
            {
                players[i] = std::make_shared<bgf::RandomPlayer<int>>("Random player", symbol);
            }
        }
        return players;
    }

    std::optional<Move<int>>
    NumericalConsoleUI::get_human_move(const Player<int> &player)
    {
        const bool oddPlayer = (player.get_symbol() == 1);

        display_message(
            player.get_name() +
            (oddPlayer ? " (Odd)" : " (Even)") +
            " - enter row, col, and number:");

        int row, col, number;

        if (!(std::cin >> row >> col >> number))
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            return std::nullopt;
        }

        if (number < 1 || number > 9 ||
            (oddPlayer && number % 2 == 0) ||
            (!oddPlayer && number % 2 != 0))
        {
            return std::nullopt;
        }

        return Move<int>(row, col, number);
    }

}
