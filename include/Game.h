#pragma once

#include "NPC.h"
#include "BattleVisitor.h"
#include "Observer.h"
#include <vector>
#include <memory>
#include <string>

class Game {
private:
    std::vector<std::unique_ptr<NPC>> npcs_;
    std::unique_ptr<BattleVisitor> battle_visitor_;
    std::shared_ptr<ConsoleObserver> console_observer_;
    std::shared_ptr<FileObserver> file_observer_;

public:
    Game();
    ~Game() = default;

    void addNPC(std::unique_ptr<NPC> npc);
    void removeDeadNPCs();
    
    void printNPCs() const;
    void printAliveNPCs() const;
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
    void startBattle(double battle_range);
    
    size_t getAliveCount() const;
    size_t getTotalCount() const;
    
    const std::vector<std::unique_ptr<NPC>>& getNPCs() const { return npcs_; }
};
