#include "MemoryConsoleUI.h"
#include <limits>

namespace bgf {

std::array<std::shared_ptr<Player<char>>, 2> MemoryConsoleUI::setup_players() {
    const std::string name1 = prompt_player_name("Player 1 (X)");
    const PlayerType type1 = prompt_player_type("Player 1 (X)");
    auto p1 = std::make_shared<Player<char>>(name1, 'X', type1);

    const std::string name2 = prompt_player_name("Player 2 (O)");
    const PlayerType type2 = prompt_player_type("Player 2 (O)");
    auto p2 = std::make_shared<Player<char>>(name2, 'O', type2);

    return {p1, p2};
}

std::optional<Move<char>> MemoryConsoleUI::get_human_move(const Player<char>& player) {
    display_message(player.get_name() + " (" + player.get_symbol() + ") - enter row and col: ");

    int row = 0;
    int col = 0;
    if (!(std::cin >> row >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return Move<char>(row, col, player.get_symbol());
}

}