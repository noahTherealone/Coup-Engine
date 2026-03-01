#pragma once

#include <iostream>
#include <istream>
#include <sstream>
#include <functional>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

struct Action;
struct Reaction;
struct Role;
struct Player;
class Game;

using PlayerID = size_t;
using RoleID = const Role*;
using ActionCondFunc = std::function<bool(Game&, PlayerID)>;
using ActionFunc = std::function<void(Game&, PlayerID, const std::vector<PlayerID>&)>;
using ReactionCondFunc = std::function<bool(Game&, PlayerID, PlayerID, const Action&, const std::vector<PlayerID>&)>;
using ReactionFunc = std::function<void(Game&, PlayerID, PlayerID, const Action&, const std::vector<PlayerID>&)>;

struct Action {
    const std::string name;
    const size_t targetCount;
    const ActionCondFunc canApply;
    const ActionFunc apply;
};

struct Reaction {
    const std::string name;
    const ReactionCondFunc canReact;
    const ReactionFunc react;
};

struct Role {
    const std::string name;
    const std::vector<Action> actions;
    const std::vector<Reaction> reactions;
};

struct Choice {
    PlayerID player;
    size_t optionCount;
};

struct _Agent {
    virtual size_t chooseAction(const Game& game, PlayerID id) = 0;
    virtual PlayerID chooseSingleTarget(const Game& game, PlayerID id) = 0;
    virtual bool chooseDoubt(const Game& game, PlayerID id) = 0;
    virtual size_t chooseReaction(const Game& game, PlayerID id) = 0;
    virtual size_t discardInfluence(const Game& game, PlayerID id) = 0;
};

class Game {
    enum class PendingChoiceType {
        ChooseAction,
        ChooseSingleTarget,
        ChooseDoubt,
        ChooseReaction,
        DiscardInfluence,
        ChooseTwoRoles
    };

    std::vector<const Role*> deck;
    std::vector<size_t> coins;
    std::vector<std::vector<const Role*>> influences;

    PlayerID whoseTurn;

public:
    const std::vector<_Agent*> agents;
    const std::unordered_map<const Role*, size_t> availableRoles;
    const std::vector<std::pair<const Role*, const Action*>> availableActions;
    const std::vector<std::pair<const Role*, const Reaction*>> availableReactions;

    size_t getCoins(PlayerID player) const;
    const std::vector<const Role*>& getInfluences(PlayerID player) const;
    bool isAlive(PlayerID player) const;
    bool isTerminal() const;

    void addCoins(PlayerID player, int delta);
    void loseInfluence(PlayerID player);

    void turn();

    Game(
        size_t playerCount,
        const std::unordered_map<const Role*, size_t>& roles,
        const std::vector<Action>& baseActions,
        const std::vector<Reaction>& baseReactions
    );

    ~Game();
};