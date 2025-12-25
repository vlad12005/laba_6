#pragma once
#include "npc.h"
#include <set>
#include <memory>

using set_t = std::set<std::shared_ptr<NPC>>;

class BattleVisitor {
    size_t distance; 
public:
    BattleVisitor(size_t dist) : distance(dist) {}

    void fight_all(set_t &npcs);
};
