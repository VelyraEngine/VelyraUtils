#include <gtest/gtest.h>
#include <deque>
#include <map>
#include <VelyraUtils/Conversions/Json.hpp>
#include <VelyraUtils/DevUtils/JsonSerializer.hpp>

#include "../Utils.hpp"

using namespace Velyra;
using namespace Velyra::Utils;

namespace {
    struct NotSerializable {
        int a = 0;
    };

    struct OnlyToJson {
        nlohmann::json toJson() const { return {}; }
    };

    struct GeneratedSerializer {
        double x = 0.0;
        std::string name;

        VL_GENERATE_JSON_SERIALIZER(GeneratedSerializer, x, name)
    };

    struct NoDefaultConstructor {
        explicit NoDefaultConstructor(int) {}

        nlohmann::json toJson() const { return {}; }
        void fromJson(const nlohmann::json&) {}
    };

    using UntaggedVariant = std::variant<int, double>;
}

TEST(TestJsonSerializable, JsonCompatibleTypes) {
    static_assert(JsonSerializable<bool>);
    static_assert(JsonSerializable<int>);
    static_assert(JsonSerializable<I64>);
    static_assert(JsonSerializable<double>);
    static_assert(JsonSerializable<std::string>);
    static_assert(JsonSerializable<nlohmann::json>);
    static_assert(JsonSerializable<const double&>);
}

TEST(TestJsonSerializable, VelyraTypes) {
    static_assert(JsonSerializable<SHAPE>);
    static_assert(JsonSerializable<TimePoint>);
    static_assert(JsonSerializable<Duration>);
}

TEST(TestJsonSerializable, MemberSerializers) {
    static_assert(JsonSerializable<ConversionData>);
    static_assert(JsonSerializable<GeneratedSerializer>);

    static_assert(!JsonSerializable<NotSerializable>);
    static_assert(!JsonSerializable<OnlyToJson>);
    static_assert(!JsonSerializable<NoDefaultConstructor>);
}

TEST(TestJsonSerializable, Wrappers) {
    static_assert(JsonSerializable<std::optional<double>>);
    static_assert(JsonSerializable<std::optional<ConversionData>>);
    static_assert(!JsonSerializable<std::optional<NotSerializable>>);

    static_assert(JsonSerializable<TaggedShape>);
    static_assert(!JsonSerializable<UntaggedVariant>);
}

TEST(TestJsonSerializable, Containers) {
    static_assert(JsonSerializable<std::vector<double>>);
    static_assert(JsonSerializable<std::deque<ConversionData>>);
    static_assert(JsonSerializable<std::map<std::string, ConversionData>>);
    static_assert(JsonSerializable<std::vector<std::vector<GeneratedSerializer>>>);

    static_assert(!JsonSerializable<std::vector<NotSerializable>>);
    static_assert(!JsonSerializable<std::map<std::string, NotSerializable>>);
}

TEST(TestJsonSerializable, RoundTripOfGeneratedSerializer) {
    GeneratedSerializer value{3.5, "rpm"};
    const auto restored = fromJson<GeneratedSerializer>(toJson(value));
    EXPECT_EQ(restored.x, 3.5);
    EXPECT_EQ(restored.name, "rpm");
}
