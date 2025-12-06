#include "Game.h"
#include "SimpleRenderer.h"
#include "NPCFactory.h"
#include <iostream>

void demonstrateRenderer() {
    std::cout << "=== Демонстрация SimpleRenderer для лабы 6 ===" << std::endl;
    
    Game game;
    SimpleRenderer renderer(500, 500, 30, 15);
    
    std::cout << "Создаем NPC в разных частях карты..." << std::endl;
    
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Grosh", 50, 50));
    game.addNPC(NPCFactory::createNPC(NPCType::KNIGHT, "Arthur", 100, 100));
    
    game.addNPC(NPCFactory::createNPC(NPCType::BEAR, "Baloo", 250, 250));
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Ugluk", 200, 300));
    
    game.addNPC(NPCFactory::createNPC(NPCType::KNIGHT, "Lancelot", 400, 400));
    game.addNPC(NPCFactory::createNPC(NPCType::BEAR, "Yogi", 450, 450));
    
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Azog", 10, 250));
    game.addNPC(NPCFactory::createNPC(NPCType::KNIGHT, "Galahad", 490, 250));
    game.addNPC(NPCFactory::createNPC(NPCType::BEAR, "Winnie", 250, 10));
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Bolg", 250, 490));
    
    renderer.renderMapWithStats(game.getNPCs(), "НАЧАЛЬНОЕ РАСПОЛОЖЕНИЕ");
    
    std::cout << "\nДетальный список NPC:" << std::endl;
    game.printNPCs();
    
    std::cout << "\nПроводим битву с дальностью 100 метров..." << std::endl;
    game.startBattle(100.0);
    
    renderer.renderMapWithStats(game.getNPCs(), "ПОСЛЕ БИТВЫ");
    
    std::cout << "\nВыжившие:" << std::endl;
    game.printAliveNPCs();
    
    std::cout << "\nСохраняем состояние в файл..." << std::endl;
    game.saveToFile("battle_result.txt");
    
    Game loaded_game;
    loaded_game.loadFromFile("battle_result.txt");
    
    std::cout << "Загружаем из файла и отображаем:" << std::endl;
    renderer.renderMapWithStats(loaded_game.getNPCs(), "ЗАГРУЖЕНО ИЗ ФАЙЛА");
}

int main() {
    try {
        demonstrateRenderer();
        
        std::cout << "\nДемонстрация завершена!" << std::endl;
        std::cout << "Проверьте файлы log.txt и battle_result.txt" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
