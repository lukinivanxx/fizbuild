#pragma once

#include <string>

class FileReference {
public:
    explicit FileReference(std::string key);

    const std::string& value() const noexcept;

    bool operator==(const FileReference&) const noexcept = default;

private:
    std::string key_;
};
