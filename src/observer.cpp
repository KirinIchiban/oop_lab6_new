#include "../include/observer.h"
#include <fstream>
#include <iostream>
#include "../include/NPC.h"


FileObserver::FileObserver(const std::string& filename) : filename(filename) {
    std::ofstream clearFile(filename, std::ios::trunc);
}

void FileObserver::notify(const std::string& message) {
    std::ofstream fout(filename, std::ios::app);
    if (!fout.is_open()) {
        std::cerr << "Could not open file " << filename << "\n";
        return;
    }
    fout << message << "\n";
}

void ConsoleObserver::notify(const std::string& message) {
    std::cout << message << "\n";
}

void ObserverManager::addObserver(std::shared_ptr<Observer> observer) {
    if (observer) {
        observers.push_back(observer);
    }
}

std::string BattleMessageFormatter::formatFight(
    const NPC& attacker,
    const NPC& defender,
    bool defenderDies,
    bool attackerDies)
{
    if (attackerDies && defenderDies) {
        return attacker.getTypeStr() + " " + attacker.getName() +
               " and " +
               defender.getTypeStr() + " " + defender.getName() +
               " killed each other";
    }
    if (defenderDies) {
        return attacker.getTypeStr() + " " + attacker.getName() +
               " killed " +
               defender.getTypeStr() + " " + defender.getName();
    }
    if (attackerDies) {
        return defender.getTypeStr() + " " + defender.getName() +
               " killed " +
               attacker.getTypeStr() + " " + attacker.getName();
    }
    return attacker.getTypeStr() + " " + attacker.getName() +
           " fought with " +
           defender.getTypeStr() + " " + defender.getName() +
           " but nobody died";
}
void ObserverManager::notify(const std::string& message) {
    for (auto& obs : observers) {
        obs->notify(message);
    }
}
