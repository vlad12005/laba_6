#include "NPC.h"

NPC::NPC(Type t, int _x, int _y, const std::string& _name)
    : type(t), x(_x), y(_y), name(_name) {}

NPC::NPC(Type t, std::istream &is) : type(t) {
    is >> x >> y >> name;
}

void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);
}

void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto &o : observers)
        o->on_fight(shared_from_this(), defender, win);
}

bool NPC::is_close(const std::shared_ptr<NPC> &other, size_t distance) const {
    double dx = x - other->x;
    double dy = y - other->y;
    return (dx*dx + dy*dy) <= (distance * distance);
}

void NPC::save(std::ostream &os) {
    os << x << " " << y << " " << name;
}
