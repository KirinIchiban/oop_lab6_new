#include <gtest/gtest.h>
#include <filesystem>
#include "include/point.h"
#include "include/NPC.h"
#include "include/factory.h"
#include "include/visitor.h"
#include "include/observer.h"
#include "include/dungeon.h"
#include <memory>
#include <fstream>

// ==================== ТЕСТЫ ДЛЯ NPC ====================
class NPCTest : public ::testing::Test {
protected:
    std::shared_ptr<NPC> elf;
    std::shared_ptr<NPC> knight;
    std::shared_ptr<NPC> druid;
    
    void SetUp() override {
        elf = std::make_shared<Elf>("Legolas", 10, 20);
        knight = std::make_shared<Knight>("Arthur", 30, 40);
        druid = std::make_shared<Druid>("Merlin", 50, 60);
    }
};

TEST_F(NPCTest, NPCCreation) {
    EXPECT_EQ(elf->getName(), "Legolas");
    EXPECT_EQ(elf->getType(), NPCtype::Elf);
    EXPECT_EQ(elf->getTypeStr(), "Elf");
    EXPECT_TRUE(elf->isAlive());
    EXPECT_EQ(elf->getX(), 10);
    EXPECT_EQ(elf->getY(), 20);
    
    EXPECT_EQ(knight->getName(), "Arthur");
    EXPECT_EQ(knight->getType(), NPCtype::Knight);
    EXPECT_EQ(knight->getTypeStr(), "Knight");
    
    EXPECT_EQ(druid->getName(), "Merlin");
    EXPECT_EQ(druid->getType(), NPCtype::Druid);
    EXPECT_EQ(druid->getTypeStr(), "Druid");
}

TEST_F(NPCTest, MarkDead) {
    EXPECT_TRUE(elf->isAlive());
    elf->mark_dead();
    EXPECT_FALSE(elf->isAlive());
}

TEST_F(NPCTest, DistanceCalculation) {
    Point p1 = elf->get_coord();
    Point p2 = knight->get_coord();
    double expected = p1.dist(p2);
    
    EXPECT_DOUBLE_EQ(elf->distanceTo(*knight), expected);
    EXPECT_DOUBLE_EQ(knight->distanceTo(*elf), expected);
}

TEST_F(NPCTest, FactoryCreation) {
    auto elf2 = NPC_factory_create::create_npc(NPCtype::Elf, "Elrond", 70, 80);
    EXPECT_EQ(elf2->getType(), NPCtype::Elf);
    EXPECT_EQ(elf2->getName(), "Elrond");
    EXPECT_EQ(elf2->getX(), 70);
    EXPECT_EQ(elf2->getY(), 80);
    
    EXPECT_THROW(NPC_factory_create::create_npc(static_cast<NPCtype>(999), "Invalid", 0, 0),
                 std::runtime_error);
}

TEST(FactoryTest, TypeParser) {
    EXPECT_EQ(NPCTypeParser::parse("Elf"), NPCtype::Elf);
    EXPECT_EQ(NPCTypeParser::parse("Druid"), NPCtype::Druid);
    EXPECT_EQ(NPCTypeParser::parse("Knight"), NPCtype::Knight);
    EXPECT_THROW(NPCTypeParser::parse("Orc"), std::runtime_error);
}

// ==================== ТЕСТЫ ДЛЯ VISITOR ====================
class VisitorTest : public ::testing::Test {
protected:
    std::shared_ptr<ObserverManager> obsManager;
    BattleNotifier* notifier;
    BattleProcessor* processor;
    BattleVisitor* visitor;
    
    std::shared_ptr<Elf> elf;
    std::shared_ptr<Knight> knight;
    std::shared_ptr<Druid> druid1;
    std::shared_ptr<Druid> druid2;
    
    void SetUp() override {
        obsManager = std::make_shared<ObserverManager>();
        notifier = new BattleNotifier(obsManager);
        processor = new BattleProcessor(*notifier);
        visitor = new BattleVisitor(*processor, 100.0);
        
        elf = std::make_shared<Elf>("Elf", 0, 0);
        knight = std::make_shared<Knight>("Knight", 10, 0);
        druid1 = std::make_shared<Druid>("Druid1", 20, 0);
        druid2 = std::make_shared<Druid>("Druid2", 30, 0);
    }
    
    void TearDown() override {
        delete visitor;
        delete processor;
        delete notifier;
    }
};

TEST_F(VisitorTest, KnightVsElf) {
    visitor->set_target(elf.get());
    visitor->visit(*knight);
    
    EXPECT_FALSE(elf->isAlive());
    EXPECT_TRUE(knight->isAlive());
}

TEST_F(VisitorTest, DruidVsDruid) {
    visitor->set_target(druid2.get());
    visitor->visit(*druid1);
    
    EXPECT_FALSE(druid1->isAlive());
    EXPECT_FALSE(druid2->isAlive());
}

TEST_F(VisitorTest, ElfVsKnight) {
    visitor->set_target(knight.get());
    visitor->visit(*elf);
    
    EXPECT_TRUE(elf->isAlive());
    EXPECT_FALSE(knight->isAlive());
}

TEST_F(VisitorTest, KnightVsDruid) {
    visitor->set_target(druid1.get());
    visitor->visit(*knight);
    
    EXPECT_TRUE(knight->isAlive());
    EXPECT_TRUE(druid1->isAlive());
}

TEST_F(VisitorTest, ElfVsElf) {
    auto elf2 = std::make_shared<Elf>("Elf2", 5, 0);
    visitor->set_target(elf2.get());
    visitor->visit(*elf);
    
    EXPECT_TRUE(elf->isAlive());
    EXPECT_TRUE(elf2->isAlive());
}

// ==================== ТЕСТЫ ДЛЯ OBSERVER ====================
class ObserverTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::remove("test_log.txt");
        std::remove("test_battle.txt");
    }
    
    void TearDown() override {
        std::remove("test_log.txt");
        std::remove("test_battle.txt");
    }
};

TEST_F(ObserverTest, FileObserver) {
    FileObserver observer("test_log.txt");
    observer.notify("Test message 1");
    observer.notify("Test message 2");
    
    std::ifstream file("test_log.txt");
    ASSERT_TRUE(file.is_open());
    
    std::string line;
    std::getline(file, line);
    EXPECT_EQ(line, "Test message 1");
    std::getline(file, line);
    EXPECT_EQ(line, "Test message 2");
}

TEST_F(ObserverTest, ConsoleObserver) {
    ConsoleObserver observer;
    EXPECT_NO_THROW(observer.notify("Test message"));
}

TEST_F(ObserverTest, ObserverManager) {
    auto manager = std::make_shared<ObserverManager>();
    auto fileObs = std::make_shared<FileObserver>("test_battle.txt");
    auto consoleObs = std::make_shared<ConsoleObserver>();
    
    manager->addObserver(fileObs);
    manager->addObserver(consoleObs);
    
    manager->notify("Battle started");
    manager->notify("Battle ended");
    
    std::ifstream file("test_battle.txt");
    ASSERT_TRUE(file.is_open());
    
    std::string line;
    std::getline(file, line);
    EXPECT_EQ(line, "Battle started");
    std::getline(file, line);
    EXPECT_EQ(line, "Battle ended");
}

TEST_F(ObserverTest, BattleMessageFormatter) {
    Elf elf("Legolas", 0, 0);
    Knight knight("Arthur", 10, 0);
    
    std::string msg1 = BattleMessageFormatter::formatFight(elf, knight, true, false);
    EXPECT_EQ(msg1, "Elf Legolas killed Knight Arthur");
    
    std::string msg2 = BattleMessageFormatter::formatFight(knight, elf, true, false);
    EXPECT_EQ(msg2, "Knight Arthur killed Elf Legolas");
    
    Druid druid1("Merlin", 0, 0);
    Druid druid2("Gandalf", 10, 0);
    std::string msg3 = BattleMessageFormatter::formatFight(druid1, druid2, true, true);
    EXPECT_EQ(msg3, "Druid Merlin and Druid Gandalf killed each other");
}

// ==================== ТЕСТЫ ДЛЯ DUNGEON ====================
class DungeonTest : public ::testing::Test {
protected:
    Dungeon dungeon;
    
    void SetUp() override {
        dungeon.addObserver(std::make_shared<ConsoleObserver>());
        dungeon.addObserver(std::make_shared<FileObserver>("dungeon_test.txt"));
    }
    
    void TearDown() override {
        std::remove("dungeon_test.txt");
    }
};

TEST_F(DungeonTest, AddNPC) {
    EXPECT_NO_THROW(dungeon.addNPC(NPCtype::Elf, "Legolas", 100, 200));
    EXPECT_NO_THROW(dungeon.addNPC(NPCtype::Knight, "Arthur", 150, 250));
    EXPECT_NO_THROW(dungeon.addNPC(NPCtype::Druid, "Merlin", 200, 300));
}

TEST_F(DungeonTest, LoadAndSave) {
    std::ofstream testFile("test_load.txt");
    testFile << "Elf Legolas 100 200\n";
    testFile << "Knight Arthur 150 250\n";
    testFile << "Druid Merlin 200 300\n";
    testFile.close();
    
    dungeon.load("test_load.txt");
    dungeon.save("test_save.txt");
    
    std::ifstream savedFile("test_save.txt");
    ASSERT_TRUE(savedFile.is_open());

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(savedFile, line)) {
        lines.push_back(line);
    }
    
    EXPECT_GE(lines.size(), 3);
    
    std::remove("test_load.txt");
    std::remove("test_save.txt");
}

TEST_F(DungeonTest, BattleSimulation) {
    dungeon.addNPC(NPCtype::Knight, "K1", 0, 0);
    dungeon.addNPC(NPCtype::Elf, "E1", 5, 0); 
    
    dungeon.battle(10);
    
    // Эльф должен быть убит рыцарем
    // Проверяем через сохранение - живые NPC сохраняются
    dungeon.save("after_battle.txt");
    
    std::ifstream file("after_battle.txt");
    std::string content((std::istreambuf_iterator<char>(file)), 
                       std::istreambuf_iterator<char>());
    
    // Должен остаться только рыцарь
    EXPECT_TRUE(content.find("Knight") != std::string::npos);
    EXPECT_TRUE(content.find("Elf") == std::string::npos);
    
    std::remove("after_battle.txt");
}

TEST(IntegrationTest, CompleteScenario) {
    Dungeon dungeon;
    dungeon.addObserver(std::make_shared<ConsoleObserver>());
    
    // 1. Создаем NPC
    dungeon.addNPC(NPCtype::Elf, "Legolas", 0, 0);
    dungeon.addNPC(NPCtype::Knight, "Arthur", 5, 0);
    dungeon.addNPC(NPCtype::Druid, "Merlin", 10, 0);
    dungeon.addNPC(NPCtype::Druid, "Gandalf", 15, 0);
    
    // 2. Проводим битву
    dungeon.battle(20);
    
    // 3. Сохраняем результат
    dungeon.save("integration_result.txt");
    
    // Проверяем файл
    std::ifstream file("integration_result.txt");
    ASSERT_TRUE(file.is_open());
    
    // Должны остаться живые NPC после битвы
    int lineCount = 0;
    std::string line;
    while (std::getline(file, line)) {
        lineCount++;
    }
    
    file.close();
    EXPECT_LE(lineCount, 2);  
    
    std::remove("integration_result.txt");
}

// ==================== ТЕСТЫ НА ГРАНИЧНЫЕ СЛУЧАИ ====================
TEST(BoundaryTest, PointBoundaries) {
    EXPECT_NO_THROW(Point(0, 0));
    EXPECT_NO_THROW(Point(500, 500));
    
    EXPECT_THROW(Point(501, 100), std::out_of_range);
    EXPECT_THROW(Point(100, 501), std::out_of_range);
}

TEST(BoundaryTest, BattleDistance) {
    Dungeon dungeon;
    
    dungeon.addNPC(NPCtype::Knight, "K1", 0, 0);
    dungeon.addNPC(NPCtype::Elf, "E1", 400, 300);
    
    testing::internal::CaptureStdout();
    dungeon.battle(10);
    std::string output = testing::internal::GetCapturedStdout();
    

    EXPECT_TRUE(output.find("kills") == std::string::npos);
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}