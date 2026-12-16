#include "BuildCheckResult.hpp"

#include <stdexcept>
#include <utility>

BuildCheckResult::BuildCheckResult(bool passed, std::string details)
    : passed_(passed), details_(std::move(details)) {
    if (details_.empty()) {
        throw std::invalid_argument("BuildCheckResult details cannot be empty");
    }
}