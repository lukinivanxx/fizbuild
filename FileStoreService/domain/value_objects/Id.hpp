#pragma once

#include <string>

template <typename Tag>
class Id {
public:
    explicit Id(std::string value);

    const std::string& value() const noexcept;
    bool operator==(const Id&) const noexcept = default;

private:
    std::string value_;
};

struct AssignmentTag {};
struct SubmissionTag {};
struct StudentTag {};

using AssignmentId = Id<AssignmentTag>;
using SubmissionId = Id<SubmissionTag>;
using StudentId    = Id<StudentTag>;
