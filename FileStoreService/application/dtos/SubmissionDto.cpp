#include "SubmissionDto.hpp"

SubmissionDto SubmissionDto::fromDomain(
    const Submission& submission,
    std::optional<AnalysisTriggerResult> analysisResult) {
    std::optional<AnalysisSummaryDto> analysisDto;
    if (analysisResult.has_value()) {
        analysisDto = AnalysisSummaryDto{
            analysisResult->triggered,
            std::move(analysisResult->status),
            std::move(analysisResult->message)};
    }

    return SubmissionDto{
        submission.id().value(),
        submission.assignmentId().value(),
        submission.studentId().value(),
        submission.fileReference().value(),
        submission.submittedAt().value(),
        submission.isOnTime(),
        std::move(analysisDto)};
}