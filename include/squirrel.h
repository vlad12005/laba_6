#pragma once
#include "NPC.h"

class Squirrel : public NPC {
public:
    Squirrel(int x, int y, const std::string& name);
    Squirrel(std::istream &is);

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Squirrel> other) override;
    bool fight(std::shared_ptr<Orc> other) override;
    bool fight(std::shared_ptr<Bear> other) override;

    void print() override;
    void save(std::ostream &os) override;
};
