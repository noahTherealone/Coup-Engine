#include "core.hpp"

struct ConsoleAgent : _Agent {
    std::istream& in;
    std::ostream& out;

    size_t chooseAction(const Game& game, PlayerID id) override;
    PlayerID chooseSingleTarget(const Game& game, PlayerID id) override;
    bool chooseDoubt(const Game& game, PlayerID id) override;
    size_t chooseReaction(const Game& game, PlayerID id) override;
    size_t discardInfluence(const Game& game, PlayerID id) override;

    ConsoleAgent(std::istream& in = std::cin, std::ostream& out = std::cout);
};