
#include "core.hpp"
#include "definitions.hpp"
#include "rng.hpp"
#include "console_agent.hpp"

size_t Game::getCoins(PlayerID player) const {
    return coins.at(player);
}

const std::vector<const Role*>& Game::getInfluences(PlayerID player) const {
    return influences[player];
}

bool Game::isAlive(PlayerID player) const {
    return influences[player].size();
}

bool Game::isTerminal() const {
    bool alive = false;
    for (PlayerID player = 0; player < agents.size(); player++) {
        if (isAlive(player)) {
            if (alive) return false;
            alive = true;
        }
    }

    return true;
}

void Game::addCoins(PlayerID player, int delta) {
    int current = static_cast<int>(coins[player]);
    int updated = std::max(0, current + delta);
    coins[player] = static_cast<size_t>(updated);
}



void Game::loseInfluence(PlayerID player) {
    if (influences[player].size() <= 1) {
        influences[player].clear();
        return;
    }

    size_t discard = agents[player]->discardInfluence(*this, player);
    
    // player must choose role to discard here
    
    influences[player].erase(influences[player].begin() + discard);
}

void Game::turn() {
    size_t action = agents[whoseTurn]->chooseAction(*this, whoseTurn);
    // choose targets as well

    if (const Role* claim = availableActions[action].first) {
        for (PlayerID id = (whoseTurn + 1) % agents.size(); id != whoseTurn; id++) {
            if (id == whoseTurn || !isAlive(id)) continue;
            // send message about claim, action and targets

            bool doubt = agents[id]->chooseDoubt(*this, id);
            
            if (id + 1 >= agents.size()) id = -1;
        }
    }
}

std::vector<std::pair<const Role*, const Action*>> collectActions(const std::vector<Action>& baseActions, const std::unordered_map<const Role*, size_t>& roleMap) {
    std::vector<std::pair<const Role*, const Action*>> pairs(baseActions.size() + roleMap.size());
    for (auto &action : baseActions) {
        pairs.push_back(std::pair<const Role*, const Action*>{nullptr, &action});
    }

    for (auto [role, _] : roleMap) {
        for (auto &action : role->actions) {
            pairs.push_back(std::pair<const Role*, const Action*>{role, &action});
        }
    }

    return pairs;
}

std::vector<std::pair<const Role*, const Reaction*>> collectReactions(const std::vector<Reaction>& baseReactions, const std::unordered_map<const Role*, size_t>& roleMap) {
    std::vector<std::pair<const Role*, const Reaction*>> pairs(baseReactions.size() + roleMap.size());
    for (auto &reaction : baseReactions) {
        pairs.push_back(std::pair<const Role*, const Reaction*>{nullptr, &reaction});
    }

    for (auto [role, _] : roleMap) {
        for (auto& reaction : role->reactions) {
            pairs.push_back(std::pair<const Role*, const Reaction*>{role, &reaction});
        }
    }

    return pairs;
}

std::vector<_Agent*> makeConsoleAgents(size_t count) {
    std::vector<_Agent*> agents;
    agents.reserve(count);
    for (size_t i = 0; i < count; i++) {
        agents.push_back(new ConsoleAgent());
    }

    return agents;
}

Game::Game(
    size_t playerCount,
    const std::unordered_map<const Role*, size_t>& roles,
    const std::vector<Action>& baseActions,
    const std::vector<Reaction>& baseReactions
) :
    agents(makeConsoleAgents(playerCount)),
    availableRoles(roles),
    availableActions(collectActions(baseActions, roles)),
    availableReactions(collectReactions(baseReactions, roles)),
    coins(std::vector<size_t>(playerCount, 2))
{
    size_t total = 0;
    for (auto [role, count] : availableRoles) {
        total += count;
    }

    deck.clear();
    deck.reserve(total);

    for (auto [role, count] : availableRoles) {
        deck.insert(deck.end(), count, role);
    }

    RNG::shuffle(deck);

    influences.clear();
    influences.resize(playerCount);
    for (PlayerID player = 0; player < playerCount; player++) {
        size_t influenceCount = 2;
        influences[player].clear();
        influences[player].reserve(influenceCount);
        for (size_t i = 0; i < influenceCount; i++) {
            influences[player].push_back(deck.back());
            deck.pop_back();
        }
    }
}

Game::~Game() {
    for (const _Agent* agent : agents) {
        delete agent;
    }
}