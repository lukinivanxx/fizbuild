#include "BuildReportDto.hpp"

BuildReportDto BuildReportDto::fromDomain(const BuildReport& report) {
    std::optional<std::chrono::system_clock::time_point> overriddenAtValue;
    if (report.overriddenAt().has_value()) {
        overriddenAtValue = report.overriddenAt()->value();
    }

    return BuildReportDto{
        report.id().value(),
        report.submissionId().value(),
        report.buildSystem().toString(),
        report.passed(),
        report.details(),
        report.analyzedAt().value(),
        report.isOverridden(),
        report.overrideComment(),
        overriddenAtValue};
}