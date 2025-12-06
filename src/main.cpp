#include "Game.h"
#include "NPCFactory.h"
#include <iostream>
#include <random>

void createRandomNPCs(Game& game, int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> pos_dis(0.0, 500.0);
    std::uniform_int_distribution<> type_dis(0, 2);
    
    std::vector<std::string> orc_names = {"Grosh", "Ugluk", "Azog", "Bolg", "Grishnakh"};
    std::vector<std::string> knight_names = {"Sir Galahad", "Sir Lancelot", "Sir Percival", "Sir Gareth", "Sir Tristan"};
    std::vector<std::string> bear_names = {"Baloo", "Yogi", "Paddington", "Winnie", "Smokey"};
    
    for (int i = 0; i < count; ++i) {
        NPCType type = static_cast<NPCType>(type_dis(gen));
        double x = pos_dis(gen);
        double y = pos_dis(gen);
        
        std::string name;
        switch (type) {
            case NPCType::ORC:
                name = orc_names[i % orc_names.size()] + std::to_string(i);
                break;
            case NPCType::KNIGHT:
                name = knight_names[i % knight_names.size()] + std::to_string(i);
                break;
            case NPCType::BEAR:
                name = bear_names[i % bear_names.size()] + std::to_string(i);
                break;
        }
        
        auto npc = NPCFactory::createNPC(type, name, x, y);
        game.addNPC(std::move(npc));
    }
}

void demonstrateBasicOperations() {
    std::cout << "=== Демонстрация базовых операций ===" << std::endl;
    
    Game game;
    
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Grosh", 100, 100));
    game.addNPC(NPCFactory::createNPC(NPCType::KNIGHT, "Sir_Galahad", 150, 150));
    game.addNPC(NPCFactory::createNPC(NPCType::BEAR, "Baloo", 200, 200));
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Ugluk", 120, 110));
    game.addNPC(NPCFactory::createNPC(NPCType::BEAR, "Yogi", 180, 190));
    
    game.printNPCs();
    
    std::cout << "\nСохраняем в файл..." << std::endl;
    game.saveToFile("npcs.txt");
    
    std::cout << "Загружаем из файла..." << std::endl;
    Game loaded_game;
    loaded_game.loadFromFile("npcs.txt");
    loaded_game.printNPCs();
    
    std::cout << std::endl;
}

void demonstrateBattle() {
    std::cout << "=== Демонстрация боевой системы ===" << std::endl;
    
    Game game;
    
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Warrior_Orc", 250, 250));
    game.addNPC(NPCFactory::createNPC(NPCType::BEAR, "Mighty_Bear", 255, 255));
    game.addNPC(NPCFactory::createNPC(NPCType::KNIGHT, "Brave_Knight", 260, 260));
    game.addNPC(NPCFactory::createNPC(NPCType::ORC, "Savage_Orc", 265, 265));
    game.addNPC(NPCFactory::createNPC(NPCType::BEAR, "Wild_Bear", 270, 270));
    
    std::cout << "До битвы:" << std::endl;
    game.printAliveNPCs();
    
    game.startBattle(20.0);
    
    std::cout << "\nПосле битвы:" << std::endl;
    game.printAliveNPCs();
    
    std::cout << std::endl;
}

void demonstrateRandomBattle() {
    std::cout << "=== Демонстрация случайной битвы ===" << std::endl;
    
    Game game;
    createRandomNPCs(game, 15);
    
    std::cout << "Создано " << game.getTotalCount() << " случайных NPC" << std::endl;
    std::cout << "Живых: " << game.getAliveCount() << std::endl;
    
    for (int round = 1; round <= 3 && game.getAliveCount() > 1; ++round) {
        std::cout << "\n--- Раунд " << round << " ---" << std::endl;
        game.startBattle(50.0);
        std::cout << "Выживших после раунда " << round << ": " << game.getAliveCount() << std::endl;
    }
    
    std::cout << "\nФинальные выжившие:" << std::endl;
    game.printAliveNPCs();
    
    std::cout << std::endl;
}

int main() {
    try {
        demonstrateBasicOperations();
        demonstrateBattle();
        demonstrateRandomBattle();
        
        std::cout << "Демонстрация завершена! Проверьте файл log.txt для логов битв." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
