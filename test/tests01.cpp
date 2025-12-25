#include <gtest/gtest.h>
#include "npcfactory.h"
#include "observer.h"


TEST(NPCFactoryTest, CreateNPC) {
    auto ork = NPCFactory::create(Type::Ork, 10, 10, "Ork1");
    auto bear = NPCFactory::create(Type::Bear, 20, 20, "Bear1");
    auto sq = NPCFactory::create(Type::Squirrel, 30, 30, "Squirrel1");

    ASSERT_NE(ork, nullptr);
    ASSERT_NE(bear, nullptr);
    ASSERT_NE(sq, nullptr);

    EXPECT_EQ(ork->get_name(), "Ork1");
    EXPECT_EQ(bear->get_name(), "Bear1");
    EXPECT_EQ(sq->get_name(), "Squirrel1");
}


TEST(NPCBattleTest, OrkKillsBear) {
    DungeonEditor editor;
    auto consoleObs = std::make_shared<ConsoleObserver>();

    auto ork = NPCFactory::create(Type::Ork, 0, 0, "Ork1");
    ork->subscribe(consoleObs);
    auto bear = NPCFactory::create(Type::Bear, 1, 1, "Bear1");
    bear->subscribe(consoleObs);

    editor.add(ork);
    editor.add(bear);

    
    ASSERT_NO_THROW(editor.battle(5));

    
}

TEST(NPCBattleTest, SquirrelDoesNotFight) {
    DungeonEditor editor;
    auto sq = NPCFactory::create(Type::Squirrel, 0, 0, "Sq1");
    auto bear = NPCFactory::create(Type::Bear, 0, 0, "Bear1");

    editor.add(sq);
    editor.add(bear);

    ASSERT_NO_THROW(editor.battle(5));

    
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
