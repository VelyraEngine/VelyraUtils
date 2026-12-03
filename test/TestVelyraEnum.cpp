#include <VelyraUtils/Logging/Logging.hpp>
#include <gtest/gtest.h>

#include "Utils.hpp"

#include <VelyraUtils/Conversions/String.hpp>

#include <atomic>
#include <thread>
#include <vector>

using namespace Velyra;

class TestVlEnum: public ::testing::Test {};

TEST_F(TestVlEnum, MyColorsToString) {
    EXPECT_EQ(_toString(COLOR_UNKNOWN), "COLOR_UNKNOWN");
    EXPECT_EQ(_toString(COLOR_RED), "COLOR_RED");
    EXPECT_EQ(_toString(COLOR_GREEN), "COLOR_GREEN");
    EXPECT_EQ(_toString(COLOR_BLUE), "COLOR_BLUE");
    EXPECT_EQ(_toString(COLOR_YELLOW), "COLOR_YELLOW");
    EXPECT_EQ(_toString(COLOR_MAX_VALUE), "COLOR_MAX_VALUE");
}

TEST_F(TestVlEnum, MyColorsFromString) {
    EXPECT_EQ(_fromString<COLOR>("COLOR_UNKNOWN"), COLOR_UNKNOWN);
    EXPECT_EQ(_fromString<COLOR>("COLOR_RED"), COLOR_RED);
    EXPECT_EQ(_fromString<COLOR>("COLOR_GREEN"), COLOR_GREEN);
    EXPECT_EQ(_fromString<COLOR>("COLOR_BLUE"), COLOR_BLUE);
    EXPECT_EQ(_fromString<COLOR>("COLOR_YELLOW"), COLOR_YELLOW);
    EXPECT_EQ(_fromString<COLOR>("COLOR_NOT_EXIST"), COLOR_MAX_VALUE);
}

TEST_F(TestVlEnum, MyColorsLog) {
    const Utils::LogPtr logger = Utils::getLogger("TEST-COLOR");

    COLOR myColor = COLOR_GREEN;
    SPDLOG_LOGGER_INFO(logger, "My Color is {} cool", myColor);
    SPDLOG_LOGGER_INFO(logger, "Another Color is {}", COLOR_BLUE);
}

TEST_F(TestVlEnum, MyShapesToString) {
    EXPECT_EQ(_toString(SHAPE_UNKNOWN), "SHAPE_UNKNOWN");
    EXPECT_EQ(_toString(SHAPE_CIRCLE), "SHAPE_CIRCLE");
    EXPECT_EQ(_toString(SHAPE_SQUARE), "SHAPE_SQUARE");
    EXPECT_EQ(_toString(SHAPE_TRIANGLE), "SHAPE_TRIANGLE");
    EXPECT_EQ(_toString(SHAPE_MAX_VALUE), "SHAPE_MAX_VALUE");
}

TEST_F(TestVlEnum, MyShapesFromString) {
    EXPECT_EQ(_fromString<SHAPE>("SHAPE_UNKNOWN"), SHAPE_UNKNOWN);
    EXPECT_EQ(_fromString<SHAPE>("SHAPE_CIRCLE"), SHAPE_CIRCLE);
    EXPECT_EQ(_fromString<SHAPE>("SHAPE_SQUARE"), SHAPE_SQUARE);
    EXPECT_EQ(_fromString<SHAPE>("SHAPE_TRIANGLE"), SHAPE_TRIANGLE);
    EXPECT_EQ(_fromString<SHAPE>("SHAPE_NOT_EXIST"), SHAPE_MAX_VALUE);
}

TEST_F(TestVlEnum, MyShapesLog) {
    const Utils::LogPtr logger = Utils::getLogger("TEST-SHAPE");

    SHAPE myShape = SHAPE_CIRCLE;
    SPDLOG_LOGGER_INFO(logger, "My shape is {} cool", myShape);
    SPDLOG_LOGGER_INFO(logger, "Another Shape is {}", SHAPE_SQUARE);
}

// Everything is built at compile time: the lookups work in constant expressions
static_assert(Utils::enumToString(COLOR_RED) == "COLOR_RED");
static_assert(Utils::enumToString(COLOR_MAX_VALUE) == "COLOR_MAX_VALUE");
static_assert(Utils::enumFromString<COLOR>("COLOR_YELLOW") == COLOR_YELLOW);
static_assert(!Utils::enumFromString<COLOR>("COLOR_MAX_VALUE").has_value());
static_assert(Utils::enumCount<COLOR>() == 5);
static_assert(Utils::enumCount<SHAPE>() == 4);
static_assert(Utils::enumIsValid<COLOR>(8));
static_assert(!Utils::enumIsValid<COLOR>(3)); // COLOR values are not contiguous
static_assert(!Utils::enumIsValid<COLOR>(COLOR_MAX_VALUE));

TEST_F(TestVlEnum, ValuesInDeclarationOrder) {
    const auto values = Utils::enumValues<COLOR>();
    ASSERT_EQ(values.size(), 5);
    EXPECT_EQ(values[0], COLOR_UNKNOWN);
    EXPECT_EQ(values[1], COLOR_RED);
    EXPECT_EQ(values[4], COLOR_YELLOW);
}

TEST_F(TestVlEnum, UnknownValues) {
    EXPECT_EQ(Utils::enumToString(static_cast<COLOR>(3)), "");
    EXPECT_FALSE(Utils::enumFromString<COLOR>("").has_value());
    EXPECT_FALSE(Utils::enumFromString<COLOR>("COLOR_RE").has_value());
    EXPECT_FALSE(Utils::enumFromString<COLOR>("COLOR_RED ").has_value());
}

TEST_F(TestVlEnum, NamesAreNullTerminated) {
    // Names come from "COLOR_RED = 1": the view must end at the name, and .data() must be usable as a C string
    for (const COLOR value: Utils::enumValues<COLOR>()) {
        const std::string_view name = Utils::enumToString(value);
        EXPECT_EQ(std::string_view(name.data()), name);
    }
}

TEST_F(TestVlEnum, FormatAndStringConversions) {
    EXPECT_EQ(fmt::format("{}", SHAPE_SQUARE), "SHAPE_SQUARE");
    EXPECT_EQ(fmt::format("[{:>14}]", SHAPE_CIRCLE), "[  SHAPE_CIRCLE]");
    EXPECT_EQ(Utils::toString(COLOR_GREEN), "COLOR_GREEN");
    EXPECT_EQ(Utils::fromString<COLOR>("COLOR_BLUE"), COLOR_BLUE);
}

TEST_F(TestVlEnum, ConcurrentFirstUse) {
    // The old implementation built its lookup maps on first use without a lock
    std::vector<std::thread> threads;
    std::atomic<int> failures = 0;
    for (int t = 0; t < 8; ++t) {
        threads.emplace_back([&failures] {
            for (int i = 0; i < 1000; ++i) {
                if (_toString(SHAPE_TRIANGLE) != "SHAPE_TRIANGLE" || _fromString<SHAPE>("SHAPE_SQUARE") != SHAPE_SQUARE) {
                    ++failures;
                }
            }
        });
    }
    for (auto& thread: threads) {
        thread.join();
    }
    EXPECT_EQ(failures, 0);
}
