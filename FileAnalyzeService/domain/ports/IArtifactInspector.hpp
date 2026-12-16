#pragma once

#include <string_view>

#include "../value_objects/BuildCheckResult.hpp"
#include "../value_objects/BuildSystem.hpp"
#include "../value_objects/FileReference.hpp"

class IArtifactInspector {
public:
    virtual ~IArtifactInspector() = default;

    virtual BuildCheckResult inspect(
        std::string_view artifactsDirectory,
        const FileReference& fileReference,
        BuildSystem expectedBuildSystem) = 0;
};