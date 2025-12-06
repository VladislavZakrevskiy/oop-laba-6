#pragma once

#include <vector>
#include <memory>

class NPC;
class Orc;
class Knight;
class Bear;
class Observer;

class BattleVisitor {
private:
    std::vector<std::weak_ptr<Observer>> observers_;
    double battle_range_;

public:
    explicit BattleVisitor(double battle_range);
    
    void addObserver(std::shared_ptr<Observer> observer);
    void removeObserver(std::shared_ptr<Observer> observer);
    
    void visit(NPC& attacker, NPC& defender);
    
    void conductBattle(std::vector<std::unique_ptr<NPC>>& npcs);

private:
    void notifyObservers(const NPC& killer, const NPC& victim);
    bool rollDice();
};
