#include "ListBuildReportsUseCase.hpp"

#include "../ApplicationErrors.hpp"

ListBuildReportsUseCase::ListBuildReportsUseCase(
    const IBuildReportRepository& reportRepo,
    const IPassphraseValidator& passphraseValidator)
    : reportRepo_(reportRepo),
      passphraseValidator_(passphraseValidator) {}

std::vector<BuildReportDto> ListBuildReportsUseCase::execute(
    const ListBuildReportsQuery& query) const {
    if (!passphraseValidator_.isValidTeacherPassphrase(query.teacherPassphrase)) {
        throw InvalidTeacherPassphraseError();
    }

    const auto reports = reportRepo_.findAll();

    std::vector<BuildReportDto> result;
    result.reserve(reports.size());

    for (const auto& report : reports) {
        result.push_back(BuildReportDto::fromDomain(report));
    }

    return result;
}