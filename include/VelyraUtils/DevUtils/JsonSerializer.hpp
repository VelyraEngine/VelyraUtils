#pragma once

#include <VelyraUtils/Conversions/Json.hpp>
#include <VelyraUtils/DevUtils/MacroExpansion.hpp>

namespace Velyra::Utils::Detail {

    template<typename T>
    void jsonAssign(nlohmann::json& j, const std::string& key, const T& value) {
        if constexpr (OptionalLike<T>) {
            // Empty optionals are left out of the object instead of being written as null
            if (!value.has_value()) {
                return;
            }
        }
        j[key] = toJson<T>(value);
    }

    template<typename T>
    void jsonRead(const nlohmann::json& j, const std::string& key, T& value) {
        if constexpr (OptionalLike<T>) {
            // A missing optional is empty, also in the strict serializer
            if (!j.contains(key)) {
                value = std::nullopt;
                return;
            }
        }
        value = fromJson<T>(j.at(key));
    }

    template<typename T>
    void jsonReadRelaxed(const nlohmann::json& j, const std::string& key, T& value) {
        if (j.contains(key)) {
            value = fromJson<T>(j.at(key));
        }
    }
}

#define VL_JSON_OBJECT_NAME _nlohmann_json
#define VL_TO_JSON(v1) Velyra::Utils::Detail::jsonAssign<decltype(v1)>(VL_JSON_OBJECT_NAME, #v1, v1);
#define VL_FROM_JSON(v1) Velyra::Utils::Detail::jsonRead<decltype(v1)>(VL_JSON_OBJECT_NAME, #v1, v1);
#define VL_FROM_JSON_RELAXED(v1) Velyra::Utils::Detail::jsonReadRelaxed<decltype(v1)>(VL_JSON_OBJECT_NAME, #v1, v1);

#define VL_GENERATE_JSON_SERIALIZER(Type, ...)                     \
    nlohmann::json toJson() const {                                 \
        nlohmann::json VL_JSON_OBJECT_NAME;                     \
        VL_EXPAND(VL_APPLY(VL_TO_JSON, __VA_ARGS__))    \
        return VL_JSON_OBJECT_NAME;                             \
    }                                                               \
                                                                    \
    void fromJson(const nlohmann::json &VL_JSON_OBJECT_NAME) {  \
        VL_EXPAND(VL_APPLY(VL_FROM_JSON, __VA_ARGS__))  \
    }

#define VL_GENERATE_JSON_SERIALIZER_RELAXED(Type, ...)              \
    nlohmann::json toJson() const {                                 \
        nlohmann::json VL_JSON_OBJECT_NAME;                     \
        VL_EXPAND(VL_APPLY(VL_TO_JSON, __VA_ARGS__))    \
        return VL_JSON_OBJECT_NAME;                             \
    }                                                               \
                                                                    \
    void fromJson(const nlohmann::json &VL_JSON_OBJECT_NAME) {  \
        VL_EXPAND(VL_APPLY(VL_FROM_JSON_RELAXED, __VA_ARGS__))  \
    }
