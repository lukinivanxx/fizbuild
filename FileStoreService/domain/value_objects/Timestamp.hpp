#pragma once

#include <chrono>
#include <compare>

template <typename Tag>
class Timestamp {
public:
    using Clock     = std::chrono::system_clock;
    using TimePoint = Clock::time_point;

    explicit Timestamp(TimePoint value);

    static Timestamp now();

    TimePoint value() const noexcept;

    auto operator<=>(const Timestamp&) const noexcept = default;
    bool operator==(const Timestamp&) const noexcept  = default;

private:
    TimePoint value_;
};

struct DueDateTag {};
struct SubmittedAtTag {};

using DueDate     = Timestamp<DueDateTag>;
using SubmittedAt = Timestamp<SubmittedAtTag>;
