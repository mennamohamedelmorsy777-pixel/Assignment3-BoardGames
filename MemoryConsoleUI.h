#pragma once

#include "BoardGame_Framework.h"

namespace bgf {

class MemoryConsoleUI : public ConsoleUI<char> {
public:
    explicit MemoryConsoleUI(int width = 3) : ConsoleUI<char>(width) {}

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};

}