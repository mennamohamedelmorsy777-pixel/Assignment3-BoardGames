#include <iostream>
#include <memory>

#include "MemoryBoard.h"
#include "MemoryConsoleUI.h"
#include "Numerical_Game.h"
#include "Infinity_Tic_Tac_Toe.h"
#include "4x4Tic-Tac-Toe.h"
#include "5 x 5 TicTacToe_Game.h"
#include "DiamondGame.h"
#include "FourInRow.h"
#include "MisereGame.h"
#include "PyramidTic-Tac-Toe.h"
#include "SUS_Game.h"
#include "Word_TicTacToe_Game.h"

        
using namespace bgf;

template<typename T , typename Board , typename UI>
void Game()
{
    auto board=std::make_shared<Board>();
    auto ui=std::make_shared<UI>();
    auto players=ui->setup_players();


    GameEngine<T>game(board , players , ui);
    game.run();
}
int main() {
    int choice;

    do {
        std::cout << "\n===== Game Menu =====\n";
        std::cout << "1. Memory Tic-Tac-Toe\n";
        std::cout << "2. Numerical Tic-Tac-Toe\n";
        std::cout << "3. Infinity Tic-Tac-Toe\n";
        std::cout << "4. 4x4 Tic-Tac-Toe\n";
        std::cout << "5. 5x5 Tic-Tac-Toe\n";
        std::cout << "6. Diamond Tic-Tac-Toe\n";
        std::cout << "7. Four In a Row\n";
        std::cout << "8. Misere Tic-Tac-Toe\n";
        std::cout << "9. Pyramid Tic-Tac-Toe\n";
        std::cout << "10. SUS\n";
        std::cout << "11. Word Tic-Tac-Toe\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose a game: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = -1;
        }

        switch(choice)
        {
            case 1:
                {
                    Game<char , MemoryBoard , MemoryConsoleUI>();
                    break;
                }
            case 2:
                {
                    Game<int , NumericalBoard , NumericalConsoleUI>();
                    break;
                }
            case 3:
                {
                    Game<char , InfinityBoard , InfinityConsoleUI>();
                    break;
                }
            case 4:
                {
                    Game<char , FourByFourBoard , FourByFourConsoleUI>();
                    break;
                }
            case 5:
                {
                    Game<char , FiveByFiveTicTacToeBoard , FiveByFiveConsoleUI>();
                    break;
                }
            case 6:
                {
                    Game<char , DiamondGameBoard , DiamondGameUI>();
                    break;
                }
            case 7:
                {
                    Game<char , FourInRowBoard , FourInRowUI>();
                    break;
                }
            case 8:
                {
                    Game<char , MisereGameBoard , MisereGameUI>();
                    break;
                }
            case 9:
                {
                    Game<char , PyramidBoard , PyramidConsoleUI>();
                    break;
                }
            case 10:
                {
                    Game<char , SUSBoard , SUSConsoleUI>();
                    break;
                }
            case 11:
                {
                    Game<char , WordTicTacToeBoard , WordConsoleUI>();
                    break;
                }
            case 0 : break;
            default: std::cout << "Invaild choice";

        }
        

    } while (choice != 0);

    return 0;
}
