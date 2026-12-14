#include "Submission.hpp"

#include <utility>

Submission createSubmission(
    SubmissionId id,
    const Assignment& assignment,
    StudentId studentId,
    FileReference fileReference,
    SubmittedAt submittedAt) {
    bool onTime = !assignment.isDeadlinePassed(submittedAt);
    return Submission(
        std::move(id),
        assignment.id(),
        std::move(studentId),
        std::move(fileReference),
        submittedAt,
        onTime);
}

Submission rehydrateSubmission(
    SubmissionId id,
    AssignmentId assignmentId,
    StudentId studentId,
    FileReference fileReference,
    SubmittedAt submittedAt,
    bool isOnTime) {
    return Submission(
        std::move(id),
        std::move(assignmentId),
        std::move(studentId),
        std::move(fileReference),
        submittedAt,
        isOnTime);
}

Submission::Submission(
    SubmissionId id,
    AssignmentId assignmentId,
    StudentId studentId,
    FileReference fileReference,
    SubmittedAt submittedAt,
    bool isOnTime)
    : id_(std::move(id)),
      assignmentId_(std::move(assignmentId)),
      studentId_(std::move(studentId)),
      fileReference_(std::move(fileReference)),
      submittedAt_(submittedAt),
      isOnTime_(isOnTime) {}

const SubmissionId& Submission::id() const noexcept {
    return id_;
}

const AssignmentId& Submission::assignmentId() const noexcept {
    return assignmentId_;
}

const StudentId& Submission::studentId() const noexcept {
    return studentId_;
}

const FileReference& Submission::fileReference() const noexcept {
    return fileReference_;
}

const SubmittedAt& Submission::submittedAt() const noexcept {
    return submittedAt_;
}

bool Submission::isOnTime() const noexcept {
    return isOnTime_;
}
