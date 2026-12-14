#include "SubmitHomeworkUseCase.hpp"

#include <stdexcept>
#include <utility>

#include "../../domain/entities/Assignment.hpp"
#include "../../domain/entities/Submission.hpp"
#include "../ApplicationErrors.hpp"

SubmitHomeworkUseCase::SubmitHomeworkUseCase(
    const IAssignmentRepository& assignmentRepo,
    ISubmissionRepository& submissionRepo,
    IFileStorage& fileStorage,
    IIdGenerator& idGenerator,
    IAnalysisTrigger& analysisTrigger)
    : assignmentRepo_(assignmentRepo),
      submissionRepo_(submissionRepo),
      fileStorage_(fileStorage),
      idGenerator_(idGenerator),
      analysisTrigger_(analysisTrigger) {}

SubmissionDto SubmitHomeworkUseCase::execute(const SubmitHomeworkCommand& command) {
    if (command.fileContent.empty()) {
        throw std::invalid_argument("Uploaded file cannot be empty");
    }

    AssignmentId assignmentId(command.assignmentId);
    StudentId studentId(command.studentId);

    const auto assignment = assignmentRepo_.findById(assignmentId);
    if (!assignment.has_value()) {
        throw AssignmentNotFoundError(command.assignmentId);
    }

    FileReference fileRef = fileStorage_.save(command.originalFilename, command.fileContent);

    try {
        Submission submission = createSubmission(
            SubmissionId(idGenerator_.nextId()),
            *assignment,
            std::move(studentId),
            fileRef);

        submissionRepo_.save(submission);

        AnalysisTriggerResult analysisResult =
            analysisTrigger_.triggerAnalysis(submission, assignment->buildSystem());

        return SubmissionDto::fromDomain(submission, std::move(analysisResult));
    } catch (...) {
        // Compensating action: remove orphaned file if metadata persistence or sync trigger fails
        try {
            fileStorage_.remove(fileRef);
        } catch (...) {
            // Suppress cleanup failure so original exception propagates
        }
        throw;
    }
}