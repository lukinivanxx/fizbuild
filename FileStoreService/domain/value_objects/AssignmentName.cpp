#include "AssignmentName.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

AssignmentName::AssignmentName(std::string value) : value_(std::move(value)) {
    bool onlySpaces = std::all_of(value_.begin(), value_.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    if (value_.empty() || onlySpaces) {
        throw std::invalid_argument("AssignmentName cannot be empty or whitespace");
    }
}

const std::string& AssignmentName::value() const noexcept {
    return value_;
}
