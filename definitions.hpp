#pragma once

#include "core.hpp"

const ActionCondFunc canAlwaysAct =
    [](Game& game, PlayerID self) -> bool {
        return true;
    };

inline ActionFunc takeCoins(size_t amount) {
    return [amount](Game& game, PlayerID self, const std::vector<PlayerID>& targets) {
        game.addCoins(self, amount);
    };
}

const ActionFunc attack = 
    [](Game& game, PlayerID self, const std::vector<PlayerID>& targets) {
        for (PlayerID target : targets) {
            game.loseInfluence(target);
        }
    };

const Action income{
    "Income",
    0,
    canAlwaysAct,
    takeCoins(1)
};

const Action foreignAid{
    "Foreign Aid",
    0,
    canAlwaysAct,
    takeCoins(2)
};

const Action coup{
    "Coup",
    1,
    canAlwaysAct,
    attack
};

const Action tax{
    "Tax",
    0,
    canAlwaysAct,
    takeCoins(3)
};

const Action steal{
    "Steal",
    1,
    canAlwaysAct,
    [](Game& game, PlayerID self, const std::vector<PlayerID>& targets) {
        for (PlayerID target : targets) {
            size_t available = game.getCoins(target);
            size_t amount = std::min(available, size_t(2));
            game.addCoins(self, amount);
            game.addCoins(target, -static_cast<int>(amount));
        }
    }
};

const Action assassinate{
    "Assassinate",
    1,
    canAlwaysAct,
    attack
};

const ReactionCondFunc canAlwaysReact = [](Game& game, PlayerID self, PlayerID actor, const Action action, const std::vector<PlayerID>& targets) -> bool {
    return true;
};

const ReactionFunc block = [](Game& game, PlayerID self, PlayerID actor, const Action action, const std::vector<PlayerID>& targets) {
    
};

inline Reaction blockAction(const Action& blockedAction, bool onlySelf = false) {
    // onlySelf: Whether the blocking action only removes oneself from the target list
    return Reaction{
        "Block " + blockedAction.name,
        [blockedAction, onlySelf](Game& game, PlayerID self, PlayerID actor, const Action& action, const std::vector<PlayerID>& targets) -> bool {
            if (&action != &blockedAction) return false;
            return !(onlySelf && std::find(targets.begin(), targets.end(), self) == targets.end());
        },
        [onlySelf](Game& game, PlayerID self, PlayerID actor, const Action& action, const std::vector<PlayerID>& targets) {
            if (!onlySelf) return;
            std::vector<PlayerID> newTargets = targets;
            newTargets.erase(std::remove(newTargets.begin(), newTargets.end(), self), newTargets.end());
            action.apply(game, actor, newTargets);
        }
    };
};

const Role duke{
    "Duke",
    {tax},
    {blockAction(foreignAid)}
};

const Role captain{
    "Captain",
    {steal},
    {blockAction(steal, true)}
};

const Role assassin{
    "Assassin",
    {assassinate},
    {}
};

const Role contessa{
    "Contessa",
    {},
    {blockAction(assassinate, true)}
};

const Role ambassador{
    "Ambassador",
    {/*add action to gain two cards from the deck and discard two*/},
    {blockAction(steal, true)}
};

const std::vector<Action> baseActions{
    income,
    foreignAid,
    coup
};

const std::vector<Reaction> baseReactions{};

const std::unordered_map<const Role*, size_t> baseGameRoles{
    {&duke, size_t(3)},
    {&captain, size_t(3)},
    {&assassin, size_t(3)},
    {&contessa, size_t(3)},
    {&ambassador, size_t(3)}
};