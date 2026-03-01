#include "console_agent.hpp"

size_t ConsoleAgent::chooseAction(const Game& game, PlayerID id) {
    out << "Choose an action\n";
    while (true) {
        std::string command;
        std::getline(in, command);
        for (size_t i = 0; i < game.availableActions.size(); i++) {
            if (!game.availableActions[i].second)
                continue;

            if (game.availableActions[i].second->name == command)
                return i;
        }

        out << "Command \"" + command + "\" is not available\n";
    }
}

PlayerID ConsoleAgent::chooseSingleTarget(const Game& game, PlayerID id) {
    out << "Choose a single target\n";
    std::string command;
    while (true) {
        std::getline(in, command);
        PlayerID id;
        try {
            id = std::stoul(command);
        }
        catch (std::exception&) {
            out << "Command \"" + command + "\" is not a valid player id\n";
            continue;
        }

        if (id >= game.agents.size()) {
            out << std::to_string(id) + "is too large\n";
            continue;
        }

        return id;
    }
}

bool ConsoleAgent::chooseDoubt(const Game& game, PlayerID id) {
    out << "Doubt?\n";
    std::string command;
    while (true) {
        std::getline(in, command);
        if (command == ""
        || command == "n"
        || command == "0")
            return false;
        
        if (command == "y"
        || command == "1"
        || command == "doubt")
            return true;
        
        out << "Invalid command\n";
    }
}

size_t ConsoleAgent::chooseReaction(const Game& game, PlayerID id) {
    out << "Choose a reaction\n";
    std::string command;
    while (true) {
        std::getline(in, command);
        for (size_t i = 0; i < game.availableReactions.size(); i++) {
            if (game.availableReactions[i].second->name == command)
                return i;
        }

        out << "Command \"" + command + "\" is not available\n";
    }
}

size_t ConsoleAgent::discardInfluence(const Game& game, PlayerID id) {
    out << "Choose influence to discard\n";
    std::string command;
    while (true) {
        std::getline(in, command);
        for (size_t i = 0; i < game.getInfluences(id).size(); i++) {
            if (game.getInfluences(id)[i]->name == command)
                return i;
        }

        out << "Influence \"" + command + "\" is not available\n";
    }
}

ConsoleAgent::ConsoleAgent(std::istream& in, std::ostream& out) : in(in), out(out) {}
