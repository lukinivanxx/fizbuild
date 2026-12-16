#include "AnalyzeSubmissionUseCase.hpp"

#include <stdexcept>
#include <utility>

#include "../../domain/entities/BuildReport.hpp"
#include "../../domain/value_objects/BuildCheckResult.hpp"
#include "../../domain/value_objects/BuildSystem.hpp"
#include "../../domain/value_objects/FileReference.hpp"
#include "../../domain/value_objects/Id.hpp"

AnalyzeSubmissionUseCase::AnalyzeSubmissionUseCase(
    IBuildReportRepository& reportRepo,
    IArtifactInspector& artifactInspector,
    IIdGenerator& idGenerator)
    : reportRepo_(reportRepo),
      artifactInspector_(artifactInspector),
      idGenerator_(idGenerator) {}

BuildReportDto AnalyzeSubmissionUseCase::execute(const AnalyzeSubmissionCommand& command) {
    if (command.artifactsDirectory.empty()) {
        throw std::invalid_argument("artifactsDirectory cannot be empty");
    }

    SubmissionId submissionId(command.submissionId);
    FileReference fileRef(command.fileReference);
    BuildSystem expectedBuildSystem = BuildSystem::fromString(command.expectedBuildSystem);

    BuildCheckResult checkResult =
        artifactInspector_.inspect(command.artifactsDirectory, fileRef, expectedBuildSystem);

    BuildReport report = createBuildReport(
        ReportId(idGenerator_.nextId()),
        std::move(submissionId),
        expectedBuildSystem,
        checkResult);

    reportRepo_.save(report);
    return BuildReportDto::fromDomain(report);
}