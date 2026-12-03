#pragma once

#include <VelyraUtils/Types/Types.hpp>

#include <chrono>

namespace Velyra {

    using namespace std::chrono_literals;

    static constexpr std::string_view STRING_FORMAT = "%Y-%m-%dT%H:%M:%S";

    using Duration = std::chrono::duration<double>;
    using TimePoint = std::chrono::time_point<std::chrono::system_clock, Duration>;

    inline TimePoint getTime(){
        return std::chrono::system_clock::now();
    }

    inline TimePoint timeFromEpoch(const U64 time) {
        return TimePoint(Duration{static_cast<double>(time)});
    }

    inline TimePoint timeFromEpoch(const double time) {
        return TimePoint(Duration{time});
    }

    /**
     * Monotonic clock. Unlike the system clock it never jumps (e.g. when NTP corrects the wall time after boot), so it
     * is the right clock for measuring intervals. On Linux this is CLOCK_MONOTONIC, which is shared by all processes
     * on the machine: time points taken in different processes (during the same boot) can be compared directly.
     */
    using SteadyClock = std::chrono::steady_clock;
    using SteadyTimePoint = SteadyClock::time_point;

    inline SteadyTimePoint getSteadyTime() {
        return SteadyClock::now();
    }

    inline I64 toNanoseconds(const SteadyTimePoint time) {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count();
    }

    inline SteadyTimePoint steadyTimeFromNanoseconds(const I64 nanoseconds) {
        return SteadyTimePoint(std::chrono::duration_cast<SteadyClock::duration>(std::chrono::nanoseconds{nanoseconds}));
    }
}