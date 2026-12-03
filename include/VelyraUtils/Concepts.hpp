#pragma once

#include <concepts>
#include <optional>
#include <string_view>
#include <type_traits>
#include <variant>
#include <nlohmann/json_fwd.hpp>

namespace Velyra::Utils {

    template<typename T>
    concept HasToJson =
        // const version
        requires (const T& t) {
            { t.toJson() } -> std::convertible_to<nlohmann::json>;
        } ||
        // non-const version
        requires (T& t) {
            { t.toJson() } -> std::convertible_to<nlohmann::json>;
        };

    template<typename T>
    concept HasFromJson =
        // const version
        requires(T& t, const nlohmann::json& j) {
            { t.fromJson(j) } -> std::same_as<void>;
        } ||
        requires(T& t, nlohmann::json& j) {
            { t.fromJson(j) } -> std::same_as<void>;
        };

    // Note: JsonSerializable (any type accepted by Utils::toJson / Utils::fromJson) lives in Conversions/Json.hpp,
    // as it needs the full nlohmann/json header and the enum/clock conversions.

    template<typename T>
    concept MapLike =
    std::ranges::range<T> &&
    requires(T t, typename T::key_type k) {
        typename T::mapped_type;
        { t[k] } -> std::same_as<typename T::mapped_type&>;
    };

    template<typename T>
    concept StringLike =
        std::same_as<std::decay_t<T>, std::string> ||
        std::same_as<std::decay_t<T>, std::string_view>;

    template<typename T>
    concept ArrayLike =
        std::ranges::range<T> &&
        !StringLike<T> &&
        !MapLike<T>;


    namespace Detail {
        template<typename T>
        struct IsOptional : std::false_type {};

        template<typename T>
        struct IsOptional<std::optional<T>> : std::true_type {};
    }

    template<typename T>
    concept OptionalLike = Detail::IsOptional<std::remove_cvref_t<T>>::value;

    /**
     * @brief A type with a static string tag, e.g. `static constexpr std::string_view type = "cube";`
     */
    template<typename T>
    concept HasTypeTag = requires {
        { T::type } -> std::convertible_to<std::string_view>;
    };

    namespace Detail {
        template<typename T>
        struct IsTaggedVariant : std::false_type {};

        template<typename... Ts>
        struct IsTaggedVariant<std::variant<Ts...>> : std::bool_constant<(HasTypeTag<Ts> && ...)> {};
    }

    /**
     * @brief A std::variant whose alternatives all have a unique static `type` tag. Such a variant is stored in JSON as
     *        the object of the held alternative plus a "type" key holding its tag.
     */
    template<typename T>
    concept TaggedVariant = Detail::IsTaggedVariant<std::remove_cvref_t<T>>::value;

}
