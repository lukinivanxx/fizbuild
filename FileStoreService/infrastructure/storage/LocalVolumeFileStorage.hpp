#pragma once

#include <cstddef>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "../../application/ports/IIdGenerator.hpp"
#include "../../domain/ports/IFileStorage.hpp"
#include "../../domain/value_objects/FileReference.hpp"

class LocalVolumeFileStorage : public IFileStorage {
public:
    LocalVolumeFileStorage(
        std::filesystem::path baseDirectory,
        IIdGenerator& idGenerator);

    FileReference save(
        std::string_view originalFilename,
        std::span<const std::byte> content) override;

    std::vector<std::byte> load(const FileReference& reference) const override;
    void remove(const FileReference& reference) override;

private:
    static std::string sanitizeFilename(std::string_view rawFilename);
    std::filesystem::path resolveSafePath(const FileReference& reference) const;

    std::filesystem::path baseDirectory_;
    IIdGenerator& idGenerator_;
};
