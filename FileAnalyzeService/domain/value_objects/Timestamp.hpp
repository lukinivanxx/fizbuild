#pragma once

#include <chrono>
#include <compare>

struct AnalyzedAtTag {};
struct OverriddenAtTag {};

template <typename Tag>
class Timestamp {
public:
    using TimePoint = std::chrono::system_clock::time_point;

    explicit Timestamp(TimePoint value) noexcept : value_(value) {}

    static Timestamp now() noexcept {
        return Timestamp(std::chrono::system_clock::now());
    }

    TimePoint value() const noexcept { return value_; }

    auto operator<=>(const Timestamp&) const = default;

private:
    TimePoint value_;
};

using AnalyzedAt = Timestamp<AnalyzedAtTag>;
using OverriddenAt = Timestamp<OverriddenAtTag>;
