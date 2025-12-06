#pragma once

#include "NPC.h"
#include <vector>
#include <memory>
#include <iostream>

class SimpleRenderer {
private:
    double map_width_;
    double map_height_;
    int grid_width_;
    int grid_height_;
    
public:
    SimpleRenderer(double map_width = 500.0, double map_height = 500.0, 
                   int grid_width = 25, int grid_height = 12);
    
    void renderMap(const std::vector<std::unique_ptr<NPC>>& npcs, 
                   std::ostream& os = std::cout) const;
    
    void renderMapWithStats(const std::vector<std::unique_ptr<NPC>>& npcs,
                           const std::string& title = "КАРТА",
                           std::ostream& os = std::cout) const;
    
private:
    char getNPCSymbol(NPCType type) const;
    void printBorder(int width, std::ostream& os) const;
};
