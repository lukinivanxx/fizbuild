#pragma once

#include <string>

class BuildCheckResult {
public:
    BuildCheckResult(bool passed, std::string details);

    bool passed() const noexcept { return passed_; }
    const std::string& details() const noexcept { return details_; }

    bool operator==(const BuildCheckResult&) const = default;

private:
    bool passed_;
    std::string details_;
};