#include "FileReference.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

FileReference::FileReference(std::string key) : key_(std::move(key)) {
    if (key_.empty()) {
        throw std::invalid_argument("FileReference cannot be empty");
    }
    if (std::any_of(key_.begin(), key_.end(), [](unsigned char ch) { return std::isspace(ch); })) {
        throw std::invalid_argument("FileReference cannot contain whitespace");
    }
    if (key_.find("..") != std::string::npos) {
        throw std::invalid_argument("FileReference cannot contain '..'");
    }
}

const std::string& FileReference::value() const noexcept {
    return key_;
}
