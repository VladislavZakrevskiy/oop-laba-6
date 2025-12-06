#include "Game.h"
#include "NPCFactory.h"
#include <iostream>
#include <fstream>
#include <algorithm>

Game::Game() {
    console_observer_ = std::make_shared<ConsoleObserver>();
    file_observer_ = std::make_shared<FileObserver>("log.txt");
}

void Game::addNPC(std::unique_ptr<NPC> npc) {
    npcs_.push_back(std::move(npc));
}

void Game::removeDeadNPCs() {
    npcs_.erase(
        std::remove_if(npcs_.begin(), npcs_.end(),
            [](const std::unique_ptr<NPC>& npc) { return !npc->isAlive(); }),
        npcs_.end()
    );
}

void Game::printNPCs() const {
    std::cout << "=== Все NPC ===" << std::endl;
    for (const auto& npc : npcs_) {
        std::cout << *npc << std::endl;
    }
    std::cout << "Всего NPC: " << npcs_.size() << std::endl;
}

void Game::printAliveNPCs() const {
    std::cout << "=== Живые NPC ===" << std::endl;
    size_t alive_count = 0;
    for (const auto& npc : npcs_) {
        if (npc->isAlive()) {
            std::cout << *npc << std::endl;
            ++alive_count;
        }
    }
    std::cout << "Живых NPC: " << alive_count << std::endl;
}

void Game::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }
    
    file << npcs_.size() << std::endl;
    for (const auto& npc : npcs_) {
        npc->serialize(file);
        file << std::endl;
    }
}

void Game::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for reading: " + filename);
    }
    
    npcs_.clear();
    
    size_t count;
    file >> count;
    file.ignore(); 
    
    for (size_t i = 0; i < count; ++i) {
        auto npc = NPCFactory::loadFromStream(file);
        npcs_.push_back(std::move(npc));
    }
}

void Game::startBattle(double battle_range) {
    battle_visitor_ = std::make_unique<BattleVisitor>(battle_range);
    battle_visitor_->addObserver(console_observer_);
    battle_visitor_->addObserver(file_observer_);
    
    std::cout << "=== Начинается битва! Дальность боя: " << battle_range << " ===" << std::endl;
    
    size_t initial_count = getAliveCount();
    battle_visitor_->conductBattle(npcs_);
    size_t final_count = getAliveCount();
    
    std::cout << "=== Битва окончена! ===" << std::endl;
    std::cout << "Было живых: " << initial_count << ", осталось: " << final_count << std::endl;
    std::cout << "Погибло: " << (initial_count - final_count) << std::endl;
}

size_t Game::getAliveCount() const {
    return std::count_if(npcs_.begin(), npcs_.end(),
        [](const std::unique_ptr<NPC>& npc) { return npc->isAlive(); });
}

size_t Game::getTotalCount() const {
    return npcs_.size();
}
