#pragma once

#include <filesystem>
#include <string>
#include <string_view>

#include "../../domain/ports/IArtifactInspector.hpp"

class ShellArtifactInspector : public IArtifactInspector {
public:
    explicit ShellArtifactInspector(
        std::filesystem::path scriptPath,
        int timeoutSeconds = 30);

    BuildCheckResult inspect(
        std::string_view artifactsDirectory,
        const FileReference& fileReference,
        BuildSystem expectedBuildSystem) override;

private:
    std::filesystem::path scriptPath_;
    int timeoutSeconds_;
};