#include "FileReference.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

FileReference::FileReference(std::string value) : value_(std::move(value)) {
    if (value_.empty()) {
        throw std::invalid_argument("FileReference cannot be empty");
    }
    const bool hasWhitespace = std::any_of(
        value_.begin(), value_.end(), [](unsigned char ch) { return std::isspace(ch) != 0; });
    if (hasWhitespace) {
        throw std::invalid_argument("FileReference cannot contain whitespace");
    }
    if (value_.find("..") != std::string::npos || value_.find('/') != std::string::npos ||
        value_.find('\\') != std::string::npos) {
        throw std::invalid_argument("FileReference contains invalid path characters");
    }
}
