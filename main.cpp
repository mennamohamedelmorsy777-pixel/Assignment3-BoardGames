#include <iostream>
#include <memory>

#include "MemoryBoard.h"
#include "MemoryConsoleUI.h"
#include "Numerical_Game.h"
#include "NumericalConsoleUI.h"

int main() {
    int choice;

    do {
        std::cout << "\n===== Game Menu =====\n";
        std::cout << "1. Memory Tic-Tac-Toe\n";
        std::cout << "2. Numerical Tic-Tac-Toe\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose a game: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = -1;
        }

        if (choice == 1) {
            auto board = std::make_shared<MemoryBoard>();
            auto ui = std::make_shared<bgf::MemoryConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<char> game(board, players, ui);
            game.run();
        }
        else if (choice == 2) {
            auto board = std::make_shared<NumericalBoard>();
            auto ui = std::make_shared<bgf::NumericalConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<int> game(board, players, ui);
            game.run();
        }
        else if (choice != 0) {
            std::cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
