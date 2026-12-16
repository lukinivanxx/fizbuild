#pragma once

#include <optional>
#include <string>

#include "../value_objects/BuildCheckResult.hpp"
#include "../value_objects/BuildSystem.hpp"
#include "../value_objects/Id.hpp"
#include "../value_objects/Timestamp.hpp"

class BuildReport {
public:
    const ReportId& id() const noexcept { return id_; }
    const SubmissionId& submissionId() const noexcept { return submissionId_; }
    BuildSystem buildSystem() const noexcept { return buildSystem_; }
    bool passed() const noexcept { return passed_; }
    const std::string& details() const noexcept { return details_; }
    AnalyzedAt analyzedAt() const noexcept { return analyzedAt_; }

    bool isOverridden() const noexcept { return overridden_; }
    const std::optional<std::string>& overrideComment() const noexcept {
        return overrideComment_;
    }
    std::optional<OverriddenAt> overriddenAt() const noexcept { return overriddenAt_; }

    void applyManualOverride(bool passed, std::string comment);

    friend BuildReport createBuildReport(
        ReportId id,
        SubmissionId submissionId,
        BuildSystem buildSystem,
        const BuildCheckResult& checkResult);

    friend BuildReport rehydrateBuildReport(
        ReportId id,
        SubmissionId submissionId,
        BuildSystem buildSystem,
        bool passed,
        std::string details,
        AnalyzedAt analyzedAt,
        bool overridden,
        std::optional<std::string> overrideComment,
        std::optional<OverriddenAt> overriddenAt);

private:
    BuildReport(
        ReportId id,
        SubmissionId submissionId,
        BuildSystem buildSystem,
        bool passed,
        std::string details,
        AnalyzedAt analyzedAt,
        bool overridden,
        std::optional<std::string> overrideComment,
        std::optional<OverriddenAt> overriddenAt);

    ReportId id_;
    SubmissionId submissionId_;
    BuildSystem buildSystem_;
    bool passed_;
    std::string details_;
    AnalyzedAt analyzedAt_;
    bool overridden_;
    std::optional<std::string> overrideComment_;
    std::optional<OverriddenAt> overriddenAt_;
};

BuildReport createBuildReport(
    ReportId id,
    SubmissionId submissionId,
    BuildSystem buildSystem,
    const BuildCheckResult& checkResult);

BuildReport rehydrateBuildReport(
    ReportId id,
    SubmissionId submissionId,
    BuildSystem buildSystem,
    bool passed,
    std::string details,
    AnalyzedAt analyzedAt,
    bool overridden,
    std::optional<std::string> overrideComment,
    std::optional<OverriddenAt> overriddenAt);