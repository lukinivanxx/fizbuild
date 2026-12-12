#pragma once

#include <string>

class AssignmentName {
public:
    explicit AssignmentName(std::string value);

    const std::string& value() const noexcept;

    bool operator==(const AssignmentName&) const noexcept = default;

private:
    std::string value_;
};
