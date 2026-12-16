#pragma once

#include <string>

class FileReference {
public:
    explicit FileReference(std::string value);

    const std::string& value() const noexcept { return value_; }
    bool operator==(const FileReference&) const = default;

private:
    std::string value_;
};