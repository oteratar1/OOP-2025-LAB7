// test_lab7.cpp
#include <gtest/gtest.h>
#include "../include/factory.hpp"
#include "../include/npc.hpp"
#include "../include/battle_manager.hpp"
#include "../include/observer.hpp"
#include "../include/dice.hpp"
#include <memory>

#include <fstream>
#include <cstdio>

// Тесты для NPC
TEST(NPCTest, CreationAndBasics) {
    auto princess = std::make_shared<Princess>("Anna", 10, 20);
    auto dragon = std::make_shared<Dragon>("Smaug", 30, 40);
    auto knight = std::make_shared<WanderingKnight>("Arthur", 50, 60);
    
    EXPECT_EQ(princess->getType(), "Princess");
    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_EQ(knight->getType(), "WanderingKnight");
    
    EXPECT_EQ(princess->getName(), "Anna");
    EXPECT_EQ(princess->getX(), 10);
    EXPECT_EQ(princess->getY(), 20);
    
    EXPECT_TRUE(princess->isAlive());
    princess->kill();
    EXPECT_FALSE(princess->isAlive());
}

TEST(NPCTest, Distances) {
    auto npc1 = std::make_shared<Princess>("P1", 0, 0);
    auto npc2 = std::make_shared<Dragon>("D1", 3, 4);
    
    // Расстояние: sqrt((3-0)² + (4-0)²) = sqrt(9 + 16) = sqrt(25) = 5
    EXPECT_DOUBLE_EQ(npc1->distanceTo(*npc2), 5.0);
}

TEST(NPCTest, MoveDistancesFromTable) {
    auto princess = std::make_shared<Princess>("P", 50, 50);
    auto dragon = std::make_shared<Dragon>("D", 50, 50);
    auto knight = std::make_shared<WanderingKnight>("K", 50, 50);
    
    // Из таблицы задания:
    EXPECT_EQ(princess->getMoveDistance(), 1);   // Принцесса: 1
    EXPECT_EQ(dragon->getMoveDistance(), 50);    // Дракон: 50
    EXPECT_EQ(knight->getMoveDistance(), 30);    // Рыцарь: 30
    
    EXPECT_EQ(princess->getAttackDistance(), 1);  // Принцесса: 1
    EXPECT_EQ(dragon->getAttackDistance(), 30);   // Дракон: 30
    EXPECT_EQ(knight->getAttackDistance(), 10);   // Рыцарь: 10
}

// Тесты для Factory
TEST(FactoryTest, CreateNPC) {
    auto princess = factoryNPC::createNPC("Princess", "Anna", 10, 20);
    auto dragon = factoryNPC::createNPC("Dragon", "Smaug", 30, 40);
    auto knight = factoryNPC::createNPC("WanderingKnight", "Arthur", 50, 60);
    
    EXPECT_NE(princess, nullptr);
    EXPECT_NE(dragon, nullptr);
    EXPECT_NE(knight, nullptr);
    
    EXPECT_EQ(princess->getType(), "Princess");
    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_EQ(knight->getType(), "WanderingKnight");
    
    // Неверный тип
    auto invalid = factoryNPC::createNPC("Unknown", "Test", 0, 0);
    EXPECT_EQ(invalid, nullptr);
    
    // Координаты за границами
    auto outOfBounds = factoryNPC::createNPC("Princess", "Test", -1, 150);
    EXPECT_EQ(outOfBounds, nullptr);
}

// Тесты для Dice (кубика)
TEST(DiceTest, RollRange) {
    for (int i = 0; i < 100; ++i) {
        int roll = Dice::roll();
        EXPECT_GE(roll, 1);
        EXPECT_LE(roll, 6);
    }
}

// Тесты для BattleManager
TEST(BattleManagerTest, Initialization) {
    BattleManager manager;
    // Должно создать 50 NPC
    EXPECT_GE(manager.getAliveCount(), 45); // Может быть меньше из-за координат за границами
    
    // Не должно быть запущено
    // manager.startSimulation() - не тестируем, это многопоточное
}

TEST(BattleManagerTest, AddRemoveNPC) {
    BattleManager manager;
    size_t initialCount = manager.getAliveCount();
    
    auto npc = factoryNPC::createNPC("Princess", "Test", 10, 10);
    manager.addNPC(npc);
    
    EXPECT_EQ(manager.getAliveCount(), initialCount + 1);
    
    // Удаление
    manager.removeNPC(npc);
    EXPECT_EQ(manager.getAliveCount(), initialCount);
}

TEST(BattleManagerTest, FileOperations) {
    BattleManager manager;
    
    // Сохраняем
    manager.saveToFile("test_save.txt");
    
    // Загружаем в другой менеджер
    BattleManager manager2;
    manager2.loadFromFile("test_save.txt");
    
    // У них должно быть одинаковое количество NPC
    EXPECT_EQ(manager.getAliveCount(), manager2.getAliveCount());
    
    // Удаляем тестовый файл
    std::remove("test_save.txt");
}

// Тесты для Observer
TEST(ObserverTest, ConsoleLogger) {
    ConsoleLogger logger;
    // Просто проверяем что не падает
    EXPECT_NO_THROW(logger.update("Test message"));
}

TEST(ObserverTest, FileLogger) {
    {
        FileLogger logger("test_log.txt");
        logger.update("Test message 1");
        logger.update("Test message 2");
    }
    
    // Проверяем что файл создался и содержит записи
    std::ifstream file("test_log.txt");
    EXPECT_TRUE(file.is_open());
    
    std::string line;
    std::getline(file, line);
    EXPECT_EQ(line, "Test message 1");
    
    std::getline(file, line);
    EXPECT_EQ(line, "Test message 2");
    
    file.close();
    std::remove("test_log.txt");
}

// Тесты для движения NPC
TEST(NPCMovementTest, MoveWithinBounds) {
    auto npc = std::make_shared<Princess>("Test", 50, 50);
    
    // Двигаем 100 раз - не должен выйти за границы
    for (int i = 0; i < 100; ++i) {
        npc->move(100, 100);
        EXPECT_GE(npc->getX(), 0);
        EXPECT_LE(npc->getX(), 99);
        EXPECT_GE(npc->getY(), 0);
        EXPECT_LE(npc->getY(), 99);
    }
}

TEST(NPCMovementTest, DeadNPCNoMove) {
    auto npc = std::make_shared<Princess>("Test", 50, 50);
    int initialX = npc->getX();
    int initialY = npc->getY();
    
    npc->kill();
    npc->move(100, 100);
    
    // Мёртвый NPC не должен двигаться
    EXPECT_EQ(npc->getX(), initialX);
    EXPECT_EQ(npc->getY(), initialY);
}

// Тест на потокобезопасность (очень простой)
TEST(ThreadSafetyTest, ConcurrentAccess) {
    BattleManager manager;
    
    // Создаем несколько потоков которые добавляют NPC
    std::vector<std::thread> threads;
    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([&manager, i]() {
            auto npc = factoryNPC::createNPC("Princess", 
                                           "Thread_" + std::to_string(i), 
                                           i * 10, i * 10);
            manager.addNPC(npc);
        });
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
    
    // Не должно быть крашей или deadlock
    EXPECT_TRUE(manager.getAliveCount() >= 50); // 50 начальных + 10 добавленных
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}