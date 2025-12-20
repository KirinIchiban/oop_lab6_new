#include "../include/dungeon.h"
#include "../include/factory.h"
#include "../include/observer.h"
#include <iostream>
#include <fstream>


void Dungeon::addNPC(const NPCtype& type, const std::string& name, unsigned int x, unsigned int y) {
    // Проверка уникальности имени
    for (const auto& npc : npcs) {
        if (npc->getName() == name) {
            std::cerr << "NPC with name '" << name << "' already exists!\n";
            return;
        }
        if (npc->getX() == x && npc->getY() == y) {
            std::cerr << "Position (" << x << ", " << y << ") is already occupied!\n";
            return;
        }
    }

    auto npc = NPC_factory_create::create_npc(type, name, x, y);
    if (npc)
        npcs.push_back(npc);
}

void Dungeon::print() const {
    for (const auto& npc : npcs) {
        std::cout << npc->getName() << " (" << npc->getTypeStr() << ") "
                  << "[" << npc->getX() << ", " << npc->getY() << "]\n";
    }
}

void Dungeon::battle(double distance) {
    auto notifier = std::make_shared<BattleNotifier>(observerManager);
    BattleProcessor processor(*notifier);
    BattleVisitor visitor(processor, distance);
    visitor.runBattles(npcs);
}

void Dungeon::load(const std::string& filename) {
    auto loaded = NPCFactory_with_file::load_from_file(filename);
    for (auto& npc : loaded) {
        npcs.push_back(std::move(npc));
    }
}

void Dungeon::save(const std::string& filename) {
    auto fileObs = std::make_shared<FileObserver>(filename);
    observerManager->addObserver(fileObs);

    for (auto& npc : npcs) {
        if (!npc->isAlive()) continue;

        std::string msg = npc->getTypeStr() + " " + npc->getName() +
                          " " + std::to_string(npc->getX()) +
                          " " + std::to_string(npc->getY());
        observerManager->notify(msg);
    }
}
