#include "OverrideBuildReportUseCase.hpp"

#include "../../domain/value_objects/Id.hpp"
#include "../ApplicationErrors.hpp"

OverrideBuildReportUseCase::OverrideBuildReportUseCase(
    IBuildReportRepository& reportRepo,
    IPassphraseValidator& passphraseValidator)
    : reportRepo_(reportRepo),
      passphraseValidator_(passphraseValidator) {}

BuildReportDto OverrideBuildReportUseCase::execute(const OverrideBuildReportCommand& command) {
    if (!passphraseValidator_.isValidTeacherPassphrase(command.teacherPassphrase)) {
        throw InvalidTeacherPassphraseError();
    }

    SubmissionId submissionId(command.submissionId);
    auto report = reportRepo_.findBySubmissionId(submissionId);
    if (!report.has_value()) {
        throw ReportNotFoundError(command.submissionId);
    }

    report->applyManualOverride(command.passed, command.comment);
    reportRepo_.save(*report);

    return BuildReportDto::fromDomain(*report);
}