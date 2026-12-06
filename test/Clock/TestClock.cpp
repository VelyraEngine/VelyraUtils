#include <gtest/gtest.h>
#include <VelyraUtils/Clock/Clock.hpp>

using namespace Velyra;

TEST(TestClock, SteadyTimeIsMonotonic) {
    const SteadyTimePoint first = getSteadyTime();
    const SteadyTimePoint second = getSteadyTime();
    EXPECT_LE(first, second);
}

TEST(TestClock, SteadyTimeNanosecondRoundTrip) {
    const SteadyTimePoint now = getSteadyTime();
    const I64 nanoseconds = toNanoseconds(now);
    EXPECT_EQ(steadyTimeFromNanoseconds(nanoseconds), now);

    EXPECT_EQ(toNanoseconds(steadyTimeFromNanoseconds(1'500'000'000)), 1'500'000'000);
}
