#include "SimpleRenderer.h"
#include <algorithm>
#include <iomanip>

SimpleRenderer::SimpleRenderer(double map_width, double map_height, int grid_width, int grid_height)
    : map_width_(map_width), map_height_(map_height), 
      grid_width_(grid_width), grid_height_(grid_height) {}

void SimpleRenderer::renderMap(const std::vector<std::unique_ptr<NPC>>& npcs, std::ostream& os) const {
    std::vector<std::vector<std::vector<const NPC*>>> grid(
        grid_height_, std::vector<std::vector<const NPC*>>(grid_width_)
    );
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            int grid_x = static_cast<int>(npc->getX() / map_width_ * grid_width_);
            int grid_y = static_cast<int>(npc->getY() / map_height_ * grid_height_);
            
            grid_x = std::max(0, std::min(grid_width_ - 1, grid_x));
            grid_y = std::max(0, std::min(grid_height_ - 1, grid_y));
            
            grid[grid_y][grid_x].push_back(npc.get());
        }
    }
    
    printBorder(grid_width_, os);
    
    for (int y = 0; y < grid_height_; ++y) {
        os << "|";
        for (int x = 0; x < grid_width_; ++x) {
            const auto& cell = grid[y][x];
            
            if (cell.empty()) {
                os << ".";
            } else if (cell.size() == 1) {
                os << getNPCSymbol(cell[0]->getType());
            } else {
                os << "*"; // Несколько NPC в одной клетке
            }
        }
        os << "|" << std::endl;
    }
    
    printBorder(grid_width_, os);
}

void SimpleRenderer::renderMapWithStats(const std::vector<std::unique_ptr<NPC>>& npcs,
                                       const std::string& title, std::ostream& os) const {
    os << "\n=== " << title << " ===" << std::endl;
    
    int total = npcs.size();
    int alive = 0;
    int orcs = 0, knights = 0, bears = 0;
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            alive++;
            switch (npc->getType()) {
                case NPCType::ORC: orcs++; break;
                case NPCType::KNIGHT: knights++; break;
                case NPCType::BEAR: bears++; break;
            }
        }
    }
    
    os << "Живых NPC: " << alive << "/" << total 
       << " | Орки: " << orcs << " | Рыцари: " << knights << " | Медведи: " << bears << std::endl;
    os << "Карта " << map_width_ << "x" << map_height_ 
       << " (сетка " << grid_width_ << "x" << grid_height_ << "):" << std::endl;
    
    renderMap(npcs, os);
    
    os << "Легенда: O=Орк, K=Рыцарь, B=Медведь, *=Несколько, .=Пусто" << std::endl;
    os << "Правила: Орки→Медведи, Рыцари→Орки, Медведи→Рыцари" << std::endl;
}

char SimpleRenderer::getNPCSymbol(NPCType type) const {
    switch (type) {
        case NPCType::ORC: return 'O';
        case NPCType::KNIGHT: return 'K';
        case NPCType::BEAR: return 'B';
        default: return '?';
    }
}

void SimpleRenderer::printBorder(int width, std::ostream& os) const {
    os << "+";
    for (int i = 0; i < width; ++i) {
        os << "-";
    }
    os << "+" << std::endl;
}
