#include <iostream>
#include <set>
#include <memory>
#include <fstream>
#include <string>

#include "NPCFactory.h"
#include "BattleVisitor.h"
#include "Observer.h"

using set_t = std::set<std::shared_ptr<NPC>>;

void print_menu() {
    std::cout << "\n--- Dungeon Editor Menu ---\n";
    std::cout << "1. Add NPC\n";
    std::cout << "2. Save NPCs to file\n";
    std::cout << "3. Load NPCs from file\n";
    std::cout << "4. Show all NPCs\n";
    std::cout << "5. Start battle mode\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose an action: ";
}

int main() {
    set_t npcs;

    auto consoleObs = std::make_shared<ConsoleObserver>();
    auto fileObs = std::make_shared<FileObserver>();

    while (true) {
        print_menu();
        int choice;
        std::cin >> choice;

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            int type;
            int x, y;
            std::string name;

            std::cout << "Select NPC type (1 - Squirrel, 2 - Orc, 3 - Bear): ";
            std::cin >> type;
            std::cout << "Enter coordinates x y (0-500): ";
            std::cin >> x >> y;
            if (x < 0 || x > 500 || y < 0 || y > 500) {
                std::cout << "Invalid coordinates! Must be 0<=x<=500, 0<=y<=500.\n";
                break;
            }

            std::cout << "Enter a unique name: ";
            std::cin >> name;

           
            bool exists = false;
            for (auto &npc : npcs) {
                if (npc->get_name() == name) {
                    exists = true;
                    break;
                }
            }
            if (exists) {
                std::cout << "Name already exists! Choose another.\n";
                break;
            }

            auto npc = NPCFactory::create(type, x, y, name);
            if (!npc) {
                std::cout << "Invalid NPC type.\n";
                break;
            }

            npc->subscribe(consoleObs);
            npc->subscribe(fileObs);
            npcs.insert(npc);

            std::cout << "NPC added.\n";
            break;
        }
        case 2: {
            std::ofstream out("npcs.txt");
            if (!out) {
                std::cout << "Failed to open file for writing.\n";
                break;
            }
            for (auto &npc : npcs)
                npc->save(out), out << "\n";
            std::cout << "NPCs saved to npcs.txt.\n";
            break;
        }
        case 3: {
            std::ifstream in("npcs.txt");
            if (!in) {
                std::cout << "Failed to open file for reading.\n";
                break;
            }
            npcs.clear();
            while (!in.eof()) {
                auto npc = NPCFactory::load(in);
                if (!npc) break;
                npc->subscribe(consoleObs);
                npc->subscribe(fileObs);
                npcs.insert(npc);
            }
            std::cout << "NPCs loaded from file.\n";
            break;
        }
        case 4: {
            if (npcs.empty()) {
                std::cout << "NPC list is empty.\n";
            } else {
                std::cout << "All NPCs:\n";
                for (auto &npc : npcs)
                    npc->print();
            }
            break;
        }
        case 5: {
            size_t distance;
            std::cout << "Enter battle range: ";
            std::cin >> distance;

            BattleVisitor battle(distance);
            battle.fight_all(npcs);

            std::cout << "Battle finished. Survivors:\n";
            for (auto &npc : npcs)
                npc->print();
            break;
        }
        default:
            std::cout << "Invalid choice.\n";
            break;
        }
    }

    return 0;
}
