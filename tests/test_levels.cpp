#include "Engine/Levels/FixedLevelStrategy.h"
#include "Engine/Levels/RandomLevelStrategy.h"
#include "Engine/Levels/InfiniteLevelStrategy.h"
#include <gtest/gtest.h>
#include <fstream>
#include <algorithm>

TEST(Levels, FixedStrategyLoadsLevels) {
    const std::string filename = "test_level.txt";

    std::ofstream file(filename);
    file << "#####\n";
    file << "#R.E#\n";
    file << "#####\n";
    file.close();

    FixedLevelStrategy strategy({filename});

    EXPECT_TRUE(strategy.HasNextLevel());
    EXPECT_EQ(strategy.GetProgress(), 0);

    LevelData level = strategy.GetNextLevel();

    EXPECT_EQ(level.difficulty, 1);
    EXPECT_EQ(level.map.size(), 3);
    EXPECT_EQ(level.map[1], "#R.E#");

    EXPECT_EQ(strategy.GetProgress(), 1);
    EXPECT_FALSE(strategy.HasNextLevel());

    EXPECT_THROW(
        strategy.GetNextLevel(),
        std::out_of_range
    );

    std::remove(filename.c_str());
}

TEST(Levels, FixedStrategyRestoresProgress) {
    FixedLevelStrategy strategy({"level1.txt", "level2.txt"});

    strategy.SetProgress(1);

    EXPECT_EQ(strategy.GetProgress(), 1);
    EXPECT_TRUE(strategy.HasNextLevel());

    EXPECT_THROW(
        strategy.SetProgress(3),
        std::invalid_argument
    );
}

TEST(Levels, RandomStrategyIncreasesDifficulty) {
    RandomLevelStrategy<3> strategy;

    LevelData first = strategy.GetNextLevel();
    LevelData second = strategy.GetNextLevel();

    EXPECT_EQ(first.difficulty, 1);
    EXPECT_EQ(second.difficulty, 2);

    EXPECT_EQ(first.map.size(), 12);
    EXPECT_EQ(first.map[0].size(), 30);

    EXPECT_EQ(strategy.GetProgress(), 2);
    EXPECT_TRUE(strategy.HasNextLevel());
}

TEST(Levels, RandomStrategyStopsAfterLastLevel) {
    RandomLevelStrategy<2> strategy;

    strategy.GetNextLevel();
    strategy.GetNextLevel();

    EXPECT_FALSE(strategy.HasNextLevel());

    EXPECT_THROW(
        strategy.GetNextLevel(),
        std::out_of_range
    );
}

TEST(Levels, InfiniteStrategyAlwaysHasNextLevel) {
    InfiniteLevelStrategy strategy;

    EXPECT_TRUE(strategy.HasNextLevel());

    LevelData first = strategy.GetNextLevel();
    LevelData second = strategy.GetNextLevel();

    EXPECT_EQ(first.difficulty, 1);
    EXPECT_EQ(second.difficulty, 2);

    EXPECT_EQ(strategy.GetProgress(), 2);
    EXPECT_TRUE(strategy.HasNextLevel());
}

TEST(Levels, InfiniteStrategyRestoresProgress) {
    InfiniteLevelStrategy strategy;

    strategy.SetProgress(4);

    EXPECT_EQ(strategy.GetProgress(), 4);

    LevelData level = strategy.GetNextLevel();

    EXPECT_EQ(level.difficulty, 5);
    EXPECT_EQ(strategy.GetProgress(), 5);

    EXPECT_THROW(
        strategy.SetProgress(-1),
        std::invalid_argument
    );
}