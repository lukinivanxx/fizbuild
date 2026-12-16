#include "GetBuildReportUseCase.hpp"

#include "../../domain/value_objects/Id.hpp"
#include "../ApplicationErrors.hpp"

GetBuildReportUseCase::GetBuildReportUseCase(const IBuildReportRepository& reportRepo)
    : reportRepo_(reportRepo) {}

BuildReportDto GetBuildReportUseCase::execute(const GetBuildReportQuery& query) const {
    SubmissionId submissionId(query.submissionId);

    const auto report = reportRepo_.findBySubmissionId(submissionId);
    if (!report.has_value()) {
        throw ReportNotFoundError(query.submissionId);
    }

    return BuildReportDto::fromDomain(*report);
}