#include "Ork.h"
#include "Squirrel.h"
#include "Bear.h"
#include <iostream>

Orc::Orc(int x, int y, const std::string& name)
    : NPC(Type::Orc, x, y, name) {}

Orc::Orc(std::istream &is)
    : NPC(Type::Orc, is) {}

bool Orc::accept(std::shared_ptr<NPC> attacker) {
    return attacker->fight(std::static_pointer_cast<Orc>(shared_from_this()));
}


bool Orc::fight(std::shared_ptr<Squirrel> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), false);
    return false;
}


bool Orc::fight(std::shared_ptr<Orc> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), true);
    return true;
}


bool Orc::fight(std::shared_ptr<Bear> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), true);
    return true;
}

void Orc::print() {
    std::cout << "Orc '" << name << "' [" << x << "," << y << "]" << std::endl;
}

void Orc::save(std::ostream &os) {
    os << static_cast<int>(Type::Orc) << " ";
    NPC::save(os);
}
