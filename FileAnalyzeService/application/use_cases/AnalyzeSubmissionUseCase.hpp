#pragma once

#include <string>

#include "../../domain/ports/IArtifactInspector.hpp"
#include "../../domain/ports/IBuildReportRepository.hpp"
#include "../dtos/BuildReportDto.hpp"
#include "../ports/IIdGenerator.hpp"

struct AnalyzeSubmissionCommand {
    std::string submissionId;
    std::string artifactsDirectory;
    std::string fileReference;
    std::string expectedBuildSystem;
};

class AnalyzeSubmissionUseCase {
public:
    AnalyzeSubmissionUseCase(
        IBuildReportRepository& reportRepo,
        IArtifactInspector& artifactInspector,
        IIdGenerator& idGenerator);

    BuildReportDto execute(const AnalyzeSubmissionCommand& command);

private:
    IBuildReportRepository& reportRepo_;
    IArtifactInspector& artifactInspector_;
    IIdGenerator& idGenerator_;
};