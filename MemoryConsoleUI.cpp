#include "MemoryConsoleUI.h"
#include <limits>

namespace bgf
{

   
    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    MemoryConsoleUI::setup_players()
    {
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        for (int i = 0; i < 2; i++)
        {
            char symbol = (i == 0) ? 'X' : 'O';
            std::cout << "player" << (i + 1) << "(" << symbol << ")" << "\n";
            std::cout << "1-Human\n";
            std::cout << "2-Random\n";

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
                players[i] = std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
            }

            else
            {
                players[i] = std::make_shared<bgf::RandomPlayer<char>>("Random player", symbol);
            }
        }
        return players;
    }

    std::optional<Move<char>> MemoryConsoleUI::get_human_move(const Player<char> &player)
    {
        display_message(player.get_name() + " (" + player.get_symbol() + ") - enter row and col: ");

        int row = 0;
        int col = 0;
        if (!(std::cin >> row >> col))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return Move<char>(row, col, player.get_symbol());
    }

}