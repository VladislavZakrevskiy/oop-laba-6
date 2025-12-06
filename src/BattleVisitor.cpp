#include "BattleVisitor.h"
#include "NPC.h"
#include "Observer.h"
#include <algorithm>
#include <random>

BattleVisitor::BattleVisitor(double battle_range) : battle_range_(battle_range) {}

void BattleVisitor::addObserver(std::shared_ptr<Observer> observer) {
    observers_.push_back(std::weak_ptr<Observer>(observer));
}

void BattleVisitor::removeObserver(std::shared_ptr<Observer> observer) {
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(),
            [&observer](const std::weak_ptr<Observer>& wp) { 
                return wp.expired() || wp.lock() == observer; 
            }),
        observers_.end()
    );
}

void BattleVisitor::visit(NPC& attacker, NPC& defender) {
    if (!attacker.isAlive() || !defender.isAlive()) {
        return;
    }
    
    if (attacker.distanceTo(defender) > battle_range_) {
        return;
    }
    
    if (attacker.canKill(defender)) {
        bool attacker_wins = rollDice();
        
        if (attacker_wins) {
            defender.kill();
            notifyObservers(attacker, defender);
        }
    }
    
    if (defender.isAlive() && defender.canKill(attacker)) {
        bool defender_wins = rollDice();
        
        if (defender_wins) {
            attacker.kill();
            notifyObservers(defender, attacker);
        }
    }
}

void BattleVisitor::conductBattle(std::vector<std::unique_ptr<NPC>>& npcs) {
    for (size_t i = 0; i < npcs.size(); ++i) {
        for (size_t j = i + 1; j < npcs.size(); ++j) {
            if (npcs[i]->isAlive() && npcs[j]->isAlive()) {
                npcs[i]->accept(*this, *npcs[j]);
            }
        }
    }
}

void BattleVisitor::notifyObservers(const NPC& killer, const NPC& victim) {
    for (auto& observer : observers_) {
        if (auto obs = observer.lock()) {
            obs->onKill(killer, victim);
        }
    }
    
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(),
            [](const std::weak_ptr<Observer>& wp) { return wp.expired(); }),
        observers_.end()
    );
}

bool BattleVisitor::rollDice() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dis(1, 6);
    
    int attack = dis(gen);
    int defense = dis(gen);
    
    return attack > defense;
}
