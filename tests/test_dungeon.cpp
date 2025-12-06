#include <gtest/gtest.h>
#include "NPCFactory.h"
#include "Game.h"
#include "BattleVisitor.h"
#include <sstream>

class DungeonTest : public ::testing::Test {
protected:
    void SetUp() override {
        game = std::make_unique<Game>();
    }
    
    std::unique_ptr<Game> game;
};

TEST_F(DungeonTest, NPCCreation) {
    auto orc = NPCFactory::createNPC(NPCType::ORC, "TestOrc", 100, 100);
    auto knight = NPCFactory::createNPC(NPCType::KNIGHT, "TestKnight", 200, 200);
    auto bear = NPCFactory::createNPC(NPCType::BEAR, "TestBear", 300, 300);
    
    EXPECT_EQ(orc->getType(), NPCType::ORC);
    EXPECT_EQ(orc->getName(), "TestOrc");
    EXPECT_EQ(orc->getX(), 100);
    EXPECT_EQ(orc->getY(), 100);
    EXPECT_TRUE(orc->isAlive());
    
    EXPECT_EQ(knight->getType(), NPCType::KNIGHT);
    EXPECT_EQ(bear->getType(), NPCType::BEAR);
}

TEST_F(DungeonTest, NPCFactory) {
    auto orc = NPCFactory::createFromString("Orc", "FactoryOrc", 50, 50);
    EXPECT_EQ(orc->getType(), NPCType::ORC);
    EXPECT_EQ(orc->getName(), "FactoryOrc");
}

TEST_F(DungeonTest, KillRules) {
    auto orc = NPCFactory::createNPC(NPCType::ORC, "TestOrc", 0, 0);
    auto knight = NPCFactory::createNPC(NPCType::KNIGHT, "TestKnight", 0, 0);
    auto bear = NPCFactory::createNPC(NPCType::BEAR, "TestBear", 0, 0);
    
    EXPECT_TRUE(orc->canKill(*bear));
    EXPECT_FALSE(orc->canKill(*knight));
    EXPECT_FALSE(orc->canKill(*orc));
    
    EXPECT_TRUE(knight->canKill(*orc));
    EXPECT_FALSE(knight->canKill(*bear));
    EXPECT_FALSE(knight->canKill(*knight));
    
    EXPECT_TRUE(bear->canKill(*knight));
    EXPECT_FALSE(bear->canKill(*orc));
    EXPECT_FALSE(bear->canKill(*bear));
}

TEST_F(DungeonTest, Distance) {
    auto npc1 = NPCFactory::createNPC(NPCType::ORC, "NPC1", 0, 0);
    auto npc2 = NPCFactory::createNPC(NPCType::KNIGHT, "NPC2", 3, 4);
    
    EXPECT_DOUBLE_EQ(npc1->distanceTo(*npc2), 5.0);
}

TEST_F(DungeonTest, GameOperations) {
    game->addNPC(NPCFactory::createNPC(NPCType::ORC, "Orc1", 100, 100));
    game->addNPC(NPCFactory::createNPC(NPCType::KNIGHT, "Knight1", 200, 200));
    
    EXPECT_EQ(game->getTotalCount(), 2u);
    EXPECT_EQ(game->getAliveCount(), 2u);
}

TEST_F(DungeonTest, Serialization) {
    auto orc = NPCFactory::createNPC(NPCType::ORC, "SerialOrc", 123, 456);
    
    std::stringstream ss;
    orc->serialize(ss);
    
    std::string type, name;
    double x, y;
    bool alive;
    
    ss >> type >> name >> x >> y >> alive;
    
    EXPECT_EQ(type, "Orc");
    EXPECT_EQ(name, "SerialOrc");
    EXPECT_DOUBLE_EQ(x, 123);
    EXPECT_DOUBLE_EQ(y, 456);
    EXPECT_TRUE(alive);
}

TEST_F(DungeonTest, BoundaryCheck) {
    EXPECT_THROW(NPCFactory::createNPC(NPCType::ORC, "OutOfBounds", -1, 100), std::invalid_argument);
    EXPECT_THROW(NPCFactory::createNPC(NPCType::ORC, "OutOfBounds", 100, 501), std::invalid_argument);
    EXPECT_NO_THROW(NPCFactory::createNPC(NPCType::ORC, "InBounds", 0, 500));
}
