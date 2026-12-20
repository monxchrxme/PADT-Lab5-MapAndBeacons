#include <gtest/gtest.h>
#include "EnvironmentManager.hpp"

TEST(EnvironmentTest, StartsEmpty) {
    EnvironmentManager env;
    EXPECT_EQ(env.getActiveChunks().get_length(), 0);
    EXPECT_EQ(env.getStaticTowers().get_length(), 0);
}

TEST(EnvironmentTest, BasicChunkGeneration) {
    EnvironmentManager env;
    env.triggerLazyGeneration({0.0, 0.0});
    EXPECT_TRUE(env.isPassable({0.0, 0.0}));
    EXPECT_GT(env.getStaticTowers().get_length(), 0);
}

TEST(EnvironmentTest, LazyGenerationOutBounds) {
    EnvironmentManager env;
    const Point2D point{1000.0, 1000.0};
    env.triggerLazyGeneration(point);
    const auto bounds = env.getWorldBounds();
    EXPECT_LE(bounds.minX, point.x);
    EXPECT_GT(bounds.maxX, point.x);
    EXPECT_LE(bounds.minY, point.y);
    EXPECT_GT(bounds.maxY, point.y);

    const int count = env.getActiveChunks().get_length();
    env.triggerLazyGeneration(point);
    EXPECT_EQ(env.getActiveChunks().get_length(), count);
}
