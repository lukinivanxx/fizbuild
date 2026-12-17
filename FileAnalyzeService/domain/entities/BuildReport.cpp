#include "BuildReport.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>

namespace {
bool isBlank(const std::string& text) {
    return std::all_of(text.begin(), text.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
}
}  // namespace

BuildReport::BuildReport(
    ReportId id,
    SubmissionId submissionId,
    BuildSystem buildSystem,
    bool passed,
    std::string details,
    AnalyzedAt analyzedAt,
    bool overridden,
    std::optional<std::string> overrideComment,
    std::optional<OverriddenAt> overriddenAt)
    : id_(std::move(id)),
      submissionId_(std::move(submissionId)),
      buildSystem_(buildSystem),
      passed_(passed),
      details_(std::move(details)),
      analyzedAt_(analyzedAt),
      overridden_(overridden),
      overrideComment_(std::move(overrideComment)),
      overriddenAt_(overriddenAt) {
    if (details_.empty() || isBlank(details_)) {
        throw std::invalid_argument("BuildReport details cannot be empty");
    }
    if (overridden_) {
        if (!overrideComment_.has_value() || isBlank(*overrideComment_)) {
            throw std::invalid_argument("Overridden BuildReport requires a non-empty comment");
        }
        if (!overriddenAt_.has_value()) {
            throw std::invalid_argument("Overridden BuildReport requires overriddenAt timestamp");
        }
    }
}

void BuildReport::applyManualOverride(bool passed, std::string comment) {
    if (comment.empty() || isBlank(comment)) {
        throw std::invalid_argument("Manual override comment cannot be empty");
    }
    passed_ = passed;
    overridden_ = true;
    overrideComment_ = std::move(comment);
    overriddenAt_ = OverriddenAt::now();
}

BuildReport createBuildReport(
    ReportId id,
    SubmissionId submissionId,
    BuildSystem buildSystem,
    const BuildCheckResult& checkResult) {
    return BuildReport(
        std::move(id),
        std::move(submissionId),
        buildSystem,
        checkResult.passed(),
        checkResult.details(),
        AnalyzedAt::now(),
        false,
        std::nullopt,
        std::nullopt);
}

BuildReport rehydrateBuildReport(
    ReportId id,
    SubmissionId submissionId,
    BuildSystem buildSystem,
    bool passed,
    std::string details,
    AnalyzedAt analyzedAt,
    bool overridden,
    std::optional<std::string> overrideComment,
    std::optional<OverriddenAt> overriddenAt) {
    return BuildReport(
        std::move(id),
        std::move(submissionId),
        buildSystem,
        passed,
        std::move(details),
        analyzedAt,
        overridden,
        std::move(overrideComment),
        overriddenAt);
}