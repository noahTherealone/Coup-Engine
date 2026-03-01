#include <iostream>
#include "core.hpp"
#include "definitions.hpp"

int main(int argc, const char** argv) {
    Game game(6, baseGameRoles, baseActions, baseReactions);
    while (!game.isTerminal()) {
        game.turn();
    }

    return 0;
}