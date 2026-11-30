#pragma once

#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <utility>
#include <variant>
#include <VelyraUtils/DevUtils/Conditions.hpp>
#include <VelyraUtils/TypeTraits.hpp>
#include <VelyraUtils/Concepts.hpp>
#include <VelyraUtils/VelyraEnum.hpp>
#include <VelyraUtils/Conversions/String.hpp>

namespace Velyra::Utils {

    template<typename T>
    nlohmann::json toJson(const T& value) {
        if constexpr (std::is_same_v<T, nlohmann::json> || std::is_same_v<T, const nlohmann::json&>) {
            return value;
        }
        else if constexpr (OptionalLike<T>) {
            // An empty optional is null
            if (!value.has_value()) {
                return nullptr;
            }
            return toJson<typename T::value_type>(*value);
        }
        else if constexpr (TaggedVariant<T>) {
            // The held alternative's object, plus its tag under "type"
            return std::visit([](const auto& alternative) {
                using Alternative = std::decay_t<decltype(alternative)>;
                nlohmann::json j = toJson<Alternative>(alternative);
                if (!j.is_object()) {
                    VL_THROW("Alternative '{}' of a tagged variant must convert to a JSON object", Alternative::type);
                }
                j["type"] = std::string(Alternative::type);
                return j;
            }, value);
        }
        else if constexpr (IsVlEnum<T>) {
            return toString(value);
        }
        else if constexpr (std::is_same_v<T, TimePoint>) {
            return toString(value);
        }
        else if constexpr (std::is_same_v<T, Duration>) {
            return toString(value);
        }
        else if constexpr (nlohmann::detail::is_compatible_type<nlohmann::json, T>::value) {
            return value;
        }
        else if constexpr (MapLike<T>) {
            nlohmann::json j = nlohmann::json::object();
            for (const auto& [key, v]: value) {
                j[toJson<decltype(key)>(key)] = toJson<decltype(v)>(v);
            }
            return j;
        }
        else if constexpr (ArrayLike<T>) {
            nlohmann::json j = nlohmann::json::array();
            for (const auto& element: value) {
                j.push_back(toJson<decltype(element)>(element));
            }
            return j;
        }
        else if constexpr(HasToJson<T>) {
            return value.toJson();
        }
        else {
            static_assert(always_false_v<T>, "Unsupported type for toJson");
            VL_THROW("Cannot convert type {} to json", typeid(T).name()); // prevent -wreturn
        }
    }

    template<typename T>
    T fromJson(const nlohmann::json& json) {
        if constexpr (std::is_same_v<T, nlohmann::json> || std::is_same_v<T, const nlohmann::json&>) {
            return json;
        }
        else if constexpr (OptionalLike<T>) {
            if (json.is_null()) {
                return std::nullopt;
            }
            return fromJson<typename T::value_type>(json);
        }
        else if constexpr (TaggedVariant<T>) {
            const std::string tag = json.at("type").get<std::string>();
            std::optional<T> result;
            [&]<std::size_t... I>(std::index_sequence<I...>) {
                // Stops at the first alternative with a matching tag
                (void)((std::variant_alternative_t<I, T>::type == tag
                    ? (result.emplace(std::in_place_index<I>, fromJson<std::variant_alternative_t<I, T>>(json)), true)
                    : false) || ...);
            }(std::make_index_sequence<std::variant_size_v<T>>{});
            if (!result.has_value()) {
                VL_THROW("Unknown type '{}' for a tagged variant", tag);
            }
            return std::move(*result);
        }
        else if constexpr (IsVlEnum<T>) {
            return fromString<T>(json.get<std::string>());
        }
        else if constexpr (std::is_same_v<T, TimePoint>) {
            return fromString<TimePoint>(json.get<std::string>());
        }
        else if constexpr (std::is_same_v<T, Duration>) {
            return fromString<Duration>(json.get<std::string>());
        }
        else if constexpr (nlohmann::detail::is_compatible_type<nlohmann::json, T>::value) {
            if constexpr (std::is_reference_v<T>) {
                return json.get_ref<T>();
            }
            else {
                return json.get<T>();
            }
        }
        else if constexpr (MapLike<T>) {
            T container;
            for (auto it = json.begin(); it != json.end(); ++it) {
                auto key = fromJson<typename T::key_type>(it.key());
                auto value = fromJson<typename T::mapped_type>(it.value());
                container[key] = value;
            }
            return container;
        }
        else if constexpr (ArrayLike<T>) {
            T container;
            for (const auto& element: json) {
                container.push_back(fromJson<typename T::value_type>(element));
            }
            return container;
        }
        else if constexpr(HasFromJson<T>) {
            T value;
            value.fromJson(json);
            return value;
        }
        else {
            static_assert(always_false_v<T>, "Unsupported type for fromJson");
            VL_THROW("Cannot convert type {} from json", typeid(T).name()); // prevent -wreturn
        }
    }

}