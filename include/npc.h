#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <cmath>

class NPC; 


struct IFightObserver {
    virtual void on_fight(const std::shared_ptr<NPC> attacker, 
                          const std::shared_ptr<NPC> defender, 
                          bool win) = 0;
    virtual ~IFightObserver() = default;
};


class NPC : public std::enable_shared_from_this<NPC> {
public:
    enum class Type {
        Unknown = 0,
        Squirrel = 1,
        Orc = 2,
        Bear = 3
    };

protected:
    Type type;
    int x{0};
    int y{0};
    std::string name;
    std::vector<std::shared_ptr<IFightObserver>> observers;

public:
    NPC(Type t, int _x, int _y, const std::string& _name);
    NPC(Type t, std::istream &is);
    virtual ~NPC() = default;

    void subscribe(std::shared_ptr<IFightObserver> observer);
    void fight_notify(const std::shared_ptr<NPC> defender, bool win);

    virtual bool accept(std::shared_ptr<NPC> attacker) = 0;

    virtual bool fight(std::shared_ptr<class Squirrel> other) = 0;
    virtual bool fight(std::shared_ptr<class Orc> other) = 0;
    virtual bool fight(std::shared_ptr<class Bear> other) = 0;

    virtual void print() = 0;
    virtual void save(std::ostream &os);

    bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;

    Type get_type() const { return type; }
    int get_x() const { return x; }
    int get_y() const { return y; }
    std::string get_name() const { return name; }
};
