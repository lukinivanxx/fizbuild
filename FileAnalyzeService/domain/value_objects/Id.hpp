#pragma once

#include <stdexcept>
#include <string>
#include <utility>

struct ReportTag {};
struct SubmissionTag {};

template <typename Tag>
class Id {
public:
    explicit Id(std::string value);

    const std::string& value() const noexcept { return value_; }

    bool operator==(const Id&) const = default;

private:
    std::string value_;
};

using ReportId = Id<ReportTag>;
using SubmissionId = Id<SubmissionTag>;