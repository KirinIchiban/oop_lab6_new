#include "../include/visitor.h"
#include "../include/NPC.h"
#include <iostream>
#include <cmath>
#include <algorithm>

void BattleNotifier::notify(NPC& attacker, NPC& defender, bool attackerDies, bool defenderDies) {
    std::string msg = BattleMessageFormatter::formatFight(attacker, defender, defenderDies, attackerDies);
    observerManager->notify(msg);
}

void BattleProcessor::processResult(NPC& attacker, NPC& defender, bool attackerDies, bool defenderDies) {
    if (defenderDies) defender.mark_dead();
    if (attackerDies) attacker.mark_dead();
    if (attackerDies || defenderDies) {
        notifier.notify(attacker, defender, attackerDies, defenderDies);
    }
}

bool BattleVisitor::canFight(NPC& attacker, NPC& defender) const {
    return attacker.isAlive() && 
           defender.isAlive() && 
           attacker.distanceTo(defender) <= battleRange;
}

void BattleVisitor::visit(Knight& knight) {
    if (!currentTarget) return;
    NPC& defender = *currentTarget;
    NPC& attacker = static_cast<NPC&>(knight);
    
    if (!canFight(attacker, defender)) return;
        if (defender.getTypeStr() == "Elf") {
        std::cout << "  Knight kills Elf!" << std::endl;
        proc.processResult(knight, defender, false, true);
    }
}

void BattleVisitor::visit(Druid& druid) {
    if (!currentTarget) return;
    NPC& defender = *currentTarget;
    NPC& attacker = static_cast<NPC&>(druid);
    
    if (!canFight(attacker, defender)) return;
        if (defender.getTypeStr() == "Druid") {
        std::cout << "  Druids kill each other!" << std::endl;
        proc.processResult(druid, defender, true, true);
    }
}

void BattleVisitor::visit(Elf& elf) {
    if (!currentTarget) return;
    NPC& defender = *currentTarget;
    NPC& attacker = static_cast<NPC&>(elf);
    
    if (!canFight(attacker, defender)) return;
        std::string defenderType = defender.getTypeStr();
    if (defenderType == "Druid" || defenderType == "Knight") {
        std::cout << "  Elf kills " << defenderType << "!" << std::endl;
        proc.processResult(elf, defender, false, true);
    }
}


void BattleVisitor::fight(NPC& attacker, NPC& defender) {
    if (!attacker.isAlive() || !defender.isAlive()) return;
    if (attacker.distanceTo(defender) > battleRange) return;

    set_target(&defender);
    attacker.accept(*this);
    set_target(nullptr);
}

void BattleVisitor::runBattles(std::vector<std::shared_ptr<NPC>>& npcs) {
    if (npcs.size() < 2) return;

    std::vector<size_t> deadIndices;

    for (size_t i = 0; i < npcs.size(); ++i) {
        auto& attacker = npcs[i];
        if (!attacker->isAlive()) continue;

        for (size_t j = 0; j < npcs.size(); ++j) {
            if (i == j) continue;
            auto& defender = npcs[j];
            if (!defender->isAlive()) continue;

            NPC& attackerRef = *attacker; 
            NPC& defenderRef = *defender;

            fight(attackerRef, defenderRef);
            fight(defenderRef, attackerRef);

            if (!defender->isAlive()) deadIndices.push_back(j);
            if (!attacker->isAlive()) deadIndices.push_back(i);
        }
    }

    std::sort(deadIndices.begin(), deadIndices.end(), std::greater<size_t>());
    deadIndices.erase(std::unique(deadIndices.begin(), deadIndices.end()), deadIndices.end());

    for (auto idx : deadIndices) {
        if (idx < npcs.size()) npcs.erase(npcs.begin() + idx);
    }
}
