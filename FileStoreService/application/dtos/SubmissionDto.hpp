#pragma once

#include <chrono>
#include <optional>
#include <string>

#include "../../domain/entities/Submission.hpp"
#include "../ports/IAnalysisTrigger.hpp"

struct AnalysisSummaryDto {
    bool triggered = false;
    std::string status;
    std::string message;
};

struct SubmissionDto {
    std::string id;
    std::string assignmentId;
    std::string studentId;
    std::string fileReference;
    std::chrono::system_clock::time_point submittedAt;
    bool isOnTime;
    std::optional<AnalysisSummaryDto> analysis;

    static SubmissionDto fromDomain(
        const Submission& submission,
        std::optional<AnalysisTriggerResult> analysisResult = std::nullopt);
};