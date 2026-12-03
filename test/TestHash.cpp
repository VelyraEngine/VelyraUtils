#include <gtest/gtest.h>
#include <VelyraUtils/Hash.hpp>

using namespace Velyra;
using namespace Velyra::Utils;

class TestHash : public ::testing::Test {};

TEST_F(TestHash, Fnv1a64ReferenceValues) {
    // Reference values from the FNV specification test suite
    EXPECT_EQ(fnv1a64(""), 0xcbf29ce484222325ULL);
    EXPECT_EQ(fnv1a64("a"), 0xaf63dc4c8601ec8cULL);
    EXPECT_EQ(fnv1a64("foobar"), 0x85944171f73967e8ULL);
}

TEST_F(TestHash, Fnv1a64IsConstexpr) {
    constexpr U64 hash = fnv1a64("/engine/1/motor/rpm");
    static_assert(hash == fnv1a64("/engine/1/motor/rpm"));
    static_assert(fnv1a64("/engine/1/motor/rpm") != fnv1a64("/engine/1/motor/rpM"));
    EXPECT_EQ(hash, fnv1a64(std::string("/engine/1/motor/rpm")));
}
