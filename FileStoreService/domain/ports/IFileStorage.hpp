#pragma once

#include <cstddef>
#include <span>
#include <string_view>
#include <vector>

#include "../value_objects/FileReference.hpp"

class IFileStorage {
public:
    virtual ~IFileStorage() = default;

    virtual FileReference save(
        std::string_view originalFilename,
        std::span<const std::byte> content) = 0;

    virtual std::vector<std::byte> load(const FileReference& reference) const = 0;
    virtual void remove(const FileReference& reference) = 0;
};
