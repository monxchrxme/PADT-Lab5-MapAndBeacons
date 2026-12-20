#include <gtest/gtest.h>
#include <numbers>
#include "exceptions/NavigationExceptions.hpp"
#include "math/AoASolver.hpp"
#include "sequences/mutable_array_sequence.hpp"

TEST(AoASolverTest, IntersectingBearings) {
    MutableArraySequence<ProcessedSignal> signals;
    signals.append({{0, 4}, 1, 0});
    signals.append({{3, 0}, 1, std::numbers::pi / 2});

    const auto result = AoASolver::solve(signals);
    EXPECT_NEAR(result.estimatedPos.x, 3.0, 1e-9);
    EXPECT_NEAR(result.estimatedPos.y, 4.0, 1e-9);
}

TEST(AoASolverTest, InsufficientOrParallelBearings) {
    MutableArraySequence<ProcessedSignal> signals;
    signals.append({{0, 4}, 1, 0});
    EXPECT_THROW(AoASolver::solve(signals), SignalLostException);
    signals.append({{3, 0}, 1, 0});
    EXPECT_THROW(AoASolver::solve(signals), TrilaterationMathException);
}
