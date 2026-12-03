#pragma once

#include <VelyraUtils/Types/Types.hpp>

#include <string_view>

namespace Velyra::Utils {

    /**
     * @brief 64-bit FNV-1a hash of a string. Usable at compile time, so the same string yields the same value in
     *        every process and every build (unlike std::hash, which is implementation defined).
     */
    constexpr U64 fnv1a64(const std::string_view str) noexcept {
        constexpr U64 offsetBasis = 0xcbf29ce484222325ULL;
        constexpr U64 prime = 0x100000001b3ULL;

        U64 hash = offsetBasis;
        for (const char c: str) {
            hash ^= static_cast<U64>(static_cast<unsigned char>(c));
            hash *= prime;
        }
        return hash;
    }

}
