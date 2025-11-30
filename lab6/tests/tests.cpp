#include <gtest/gtest.h>
#include "../include/npc.h"
#include "../include/factory.h"
#include "../include/dungeon.h"
#include "../include/observer.h"

TEST(NPCTest, DragonCreation) {
    auto dragon = NPCFactory::createNPC("Dragon", 100, 200, "Smaug");
    ASSERT_NE(dragon, nullptr);
    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_EQ(dragon->getName(), "Smaug");
    EXPECT_EQ(dragon->getX(), 100);
    EXPECT_EQ(dragon->getY(), 200);
}

TEST(NPCTest, BullCreation) {
    auto bull = NPCFactory::createNPC("Bull", 50, 75, "Ferdinand");
    ASSERT_NE(bull, nullptr);
    EXPECT_EQ(bull->getType(), "Bull");
    EXPECT_EQ(bull->getName(), "Ferdinand");
}

TEST(NPCTest, ToadCreation) {
    auto toad = NPCFactory::createNPC("Toad", 10, 20, "Kermit");
    ASSERT_NE(toad, nullptr);
    EXPECT_EQ(toad->getType(), "Toad");
    EXPECT_EQ(toad->getName(), "Kermit");
}

TEST(NPCTest, DistanceCalculation) {
    auto npc1 = NPCFactory::createNPC("Dragon", 0, 0, "Test1");
    auto npc2 = NPCFactory::createNPC("Bull", 3, 4, "Test2");
    
    EXPECT_DOUBLE_EQ(npc1->distanceTo(*npc2), 5.0);
}

TEST(CombatTest, DragonKillsBull) {
    Dungeon dungeon;
    auto consoleObserver = std::make_shared<ConsoleObserver>();
    dungeon.addObserver(consoleObserver);
    
    auto dragon = NPCFactory::createNPC("Dragon", 0, 0, "Dragon1");
    auto bull = NPCFactory::createNPC("Bull", 1, 1, "Bull1");
    
    dungeon.addNPC(dragon);
    dungeon.addNPC(bull);
    
    EXPECT_EQ(dungeon.getNPCCount(), 2);
    dungeon.combat(10); // Дальность достаточна
    EXPECT_EQ(dungeon.getNPCCount(), 1); // Должен остаться только дракон
}

TEST(CombatTest, BullKillsToad) {
    Dungeon dungeon;
    auto consoleObserver = std::make_shared<ConsoleObserver>();
    dungeon.addObserver(consoleObserver);
    
    auto bull = NPCFactory::createNPC("Bull", 0, 0, "Bull1");
    auto toad = NPCFactory::createNPC("Toad", 1, 1, "Toad1");
    
    dungeon.addNPC(bull);
    dungeon.addNPC(toad);
    
    EXPECT_EQ(dungeon.getNPCCount(), 2);
    dungeon.combat(10);
    EXPECT_EQ(dungeon.getNPCCount(), 1); // Должен остаться только бык
}

TEST(CombatTest, ToadDoesNotKill) {
    Dungeon dungeon;
    auto consoleObserver = std::make_shared<ConsoleObserver>();
    dungeon.addObserver(consoleObserver);
    
    auto toad = NPCFactory::createNPC("Toad", 0, 0, "Toad1");
    auto dragon = NPCFactory::createNPC("Dragon", 1, 1, "Dragon1");
    
    dungeon.addNPC(toad);
    dungeon.addNPC(dragon);
    
    EXPECT_EQ(dungeon.getNPCCount(), 2);
    dungeon.combat(10);
    EXPECT_EQ(dungeon.getNPCCount(), 2); // Оба должны выжить
}

TEST(FileTest, SaveAndLoad) {
    Dungeon dungeon;
    
    auto dragon = NPCFactory::createNPC("Dragon", 10, 20, "TestDragon");
    auto bull = NPCFactory::createNPC("Bull", 30, 40, "TestBull");
    
    dungeon.addNPC(dragon);
    dungeon.addNPC(bull);
    
    dungeon.saveToFile("test_save.txt");
    
    Dungeon loadedDungeon;
    loadedDungeon.loadFromFile("test_save.txt");
    
    EXPECT_EQ(loadedDungeon.getNPCCount(), 2);
}

TEST(FactoryTest, InvalidType) {
    auto invalid = NPCFactory::createNPC("InvalidType", 0, 0, "Test");
    EXPECT_EQ(invalid, nullptr);
}