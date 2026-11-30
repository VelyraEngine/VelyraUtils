#include <gtest/gtest.h>
#include <deque>
#include <VelyraUtils/Conversions/Json.hpp>

#include "../Utils.hpp"

using namespace Velyra;
using namespace Velyra::Utils;

class TestToJson : public ::testing::Test {};

struct NoConversionData {
    int a = 0;
};

TEST_F(TestToJson, BasicTypes) {
    EXPECT_EQ(toJson<int>(5).get<int>(), 5);
    EXPECT_EQ(toJson<double>(3.14).get<double>(), 3.14);
}

TEST_F(TestToJson, MemberToJson) {
    ConversionData data;
    nlohmann::json j = data.toJson();

    EXPECT_EQ(j, toJson<ConversionData>(data));
}

TEST_F(TestToJson, VlEnum) {
    SHAPE someShape = SHAPE_TRIANGLE;
    const nlohmann::json expected = "SHAPE_TRIANGLE";
    EXPECT_EQ(toJson<SHAPE>(someShape), expected);
}

TEST_F(TestToJson, Arrays) {
    const std::vector<double> vd = {1.0, 2.0, 3.0};
    const nlohmann::json vdj = {1.0, 2.0, 3.0};
    EXPECT_EQ(toJson<std::vector<double>>(vd), vdj);

    const std::deque<ConversionData> dc = {
        ConversionData(),
        ConversionData()
    };
    const nlohmann::json dcj = nlohmann::json::parse(R"(
  [
    {
      "b": 0,
      "c": "poeder"
    },
    {
      "b": 0,
      "c": "poeder"
    }
  ]
)");
    EXPECT_EQ(toJson<std::deque<ConversionData>>(dc), dcj);
}

TEST_F(TestToJson, Maps) {
    const std::map<std::string, int> msi = {
        {"one", 1},
        {"two", 2}
    };
    const nlohmann::json msij = {
        {"one", 1},
        {"two", 2}
    };
    const nlohmann::json converted = toJson<std::map<std::string, int>>(msi);
    EXPECT_EQ(converted, msij);
}

TEST_F(TestToJson, NlohmannJsonType) {
    const nlohmann::json j = {
        {"key1", "value1"},
        {"key2", 42}
    };
    const auto result = toJson<nlohmann::json>(j);
    EXPECT_EQ(result, j);
}
TEST_F(TestToJson, Optional) {
    const std::optional<int> empty;
    EXPECT_TRUE(toJson(empty).is_null());

    const std::optional<int> filled = 5;
    EXPECT_EQ(toJson(filled).get<int>(), 5);

    const std::optional<ConversionData> data = ConversionData();
    EXPECT_EQ(toJson(data), ConversionData().toJson());
}

TEST_F(TestToJson, TaggedVariant) {
    const TaggedShape circle = CircleShape{.radius = 2.0};
    const nlohmann::json expectedCircle = {{"type", "circle"}, {"radius", 2.0}};
    EXPECT_EQ(toJson(circle), expectedCircle);

    const TaggedShape square = SquareShape{.side = 3.0};
    const nlohmann::json expectedSquare = {{"type", "square"}, {"side", 3.0}};
    EXPECT_EQ(toJson(square), expectedSquare);
}

TEST_F(TestToJson, ConceptsForNewTypes) {
    static_assert(OptionalLike<std::optional<int>>);
    static_assert(!OptionalLike<int>);
    static_assert(TaggedVariant<TaggedShape>);
    static_assert(!TaggedVariant<std::variant<int, double>>);
    static_assert(!TaggedVariant<CircleShape>);
}
