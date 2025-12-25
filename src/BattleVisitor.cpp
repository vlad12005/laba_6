#include "BattleVisitor.h"


set_t fight(const set_t &npcs, size_t distance) {
    set_t dead_list;

    for (const auto &attacker : npcs) {
        if (dead_list.find(attacker) != dead_list.end()) continue;
        for (const auto &defender : npcs) {
            if (attacker != defender &&
                attacker->is_close(defender, distance) &&
                dead_list.find(defender) == dead_list.end()) {

                if (defender->accept(attacker))
                    dead_list.insert(defender);
            }
        }
    }

    return dead_list;
}


void BattleVisitor::fight_all(set_t &npcs) {
    set_t dead = ::fight(npcs, distance);
    for (auto &npc : dead) {
        npcs.erase(npc);
    }
}
