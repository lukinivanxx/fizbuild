#include "LocalVolumeFileStorage.hpp"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>

LocalVolumeFileStorage::LocalVolumeFileStorage(
    std::filesystem::path baseDirectory,
    IIdGenerator& idGenerator)
    : baseDirectory_(std::filesystem::weakly_canonical(baseDirectory)),
      idGenerator_(idGenerator) {
    std::error_code ec;
    std::filesystem::create_directories(baseDirectory_, ec);
    if (ec) {
        throw std::runtime_error(
            "Failed to create storage directory '" + baseDirectory_.string() + "': " + ec.message());
    }
}

std::string LocalVolumeFileStorage::sanitizeFilename(std::string_view rawFilename) {
    // Strip any client-supplied directory paths (e.g. "../../foo.zip" -> "foo.zip")
    std::string baseName = std::filesystem::path(rawFilename).filename().string();

    if (baseName.empty() || baseName == "." || baseName == "..") {
        return "artifact.bin";
    }

    // Replace whitespace or unsafe characters so FileReference invariants always hold
    for (char& ch : baseName) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (std::isspace(uch) || ch == '/' || ch == '\\') {
            ch = '_';
        }
    }

    // Collapse any accidental ".." sequences
    std::size_t pos = 0;
    while ((pos = baseName.find("..", pos)) != std::string::npos) {
        baseName.replace(pos, 2, "_");
    }

    return baseName;
}

std::filesystem::path LocalVolumeFileStorage::resolveSafePath(
    const FileReference& reference) const {
    std::filesystem::path candidate =
        std::filesystem::weakly_canonical(baseDirectory_ / reference.value());

    // Ensure the resolved path stays strictly inside baseDirectory_
    auto [baseEnd, candIt] = std::mismatch(
        baseDirectory_.begin(), baseDirectory_.end(),
        candidate.begin(), candidate.end());

    if (baseEnd != baseDirectory_.end() || candIt == candidate.end()) {
        throw std::invalid_argument("Invalid file reference outside storage directory");
    }

    return candidate;
}

FileReference LocalVolumeFileStorage::save(
    std::string_view originalFilename,
    std::span<const std::byte> content) {
    std::string safeName = sanitizeFilename(originalFilename);
    std::string storedKey = idGenerator_.nextId() + "_" + safeName;

    FileReference reference(storedKey);
    std::filesystem::path targetPath = resolveSafePath(reference);

    std::ofstream out(targetPath, std::ios::binary | std::ios::trunc);
    if (!out) {
        throw std::runtime_error("Failed to open file for writing: " + targetPath.string());
    }

    if (!content.empty()) {
        out.write(
            reinterpret_cast<const char*>(content.data()),
            static_cast<std::streamsize>(content.size()));
    }

    if (!out.good()) {
        throw std::runtime_error("Failed while writing artifact to disk: " + targetPath.string());
    }

    return reference;
}

std::vector<std::byte> LocalVolumeFileStorage::load(const FileReference& reference) const {
    std::filesystem::path targetPath = resolveSafePath(reference);

    std::ifstream in(targetPath, std::ios::binary | std::ios::ate);
    if (!in) {
        throw std::runtime_error("Artifact not found on disk: " + reference.value());
    }

    std::streamsize size = in.tellg();
    if (size < 0) {
        throw std::runtime_error("Failed to determine artifact size: " + reference.value());
    }
    in.seekg(0, std::ios::beg);

    std::vector<std::byte> buffer(static_cast<std::size_t>(size));
    if (size > 0) {
        if (!in.read(reinterpret_cast<char*>(buffer.data()), size)) {
            throw std::runtime_error("Failed while reading artifact: " + reference.value());
        }
    }

    return buffer;
}

void LocalVolumeFileStorage::remove(const FileReference& reference) {
    std::filesystem::path targetPath = resolveSafePath(reference);
    std::error_code ec;
    std::filesystem::remove(targetPath, ec);
    if (ec) {
        throw std::runtime_error(
            "Failed to remove artifact '" + reference.value() + "': " + ec.message());
    }
}
