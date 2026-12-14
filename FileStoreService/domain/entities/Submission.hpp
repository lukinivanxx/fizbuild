#pragma once

#include "Assignment.hpp"
#include "../value_objects/FileReference.hpp"
#include "../value_objects/Id.hpp"
#include "../value_objects/Timestamp.hpp"

class Submission {
public:
    const SubmissionId& id() const noexcept;
    const AssignmentId& assignmentId() const noexcept;
    const StudentId& studentId() const noexcept;
    const FileReference& fileReference() const noexcept;
    const SubmittedAt& submittedAt() const noexcept;
    bool isOnTime() const noexcept;

private:
    Submission(
        SubmissionId id,
        AssignmentId assignmentId,
        StudentId studentId,
        FileReference fileReference,
        SubmittedAt submittedAt,
        bool isOnTime);

    friend Submission createSubmission(
        SubmissionId id,
        const Assignment& assignment,
        StudentId studentId,
        FileReference fileReference,
        SubmittedAt submittedAt);

    friend Submission rehydrateSubmission(
        SubmissionId id,
        AssignmentId assignmentId,
        StudentId studentId,
        FileReference fileReference,
        SubmittedAt submittedAt,
        bool isOnTime);

    SubmissionId id_;
    AssignmentId assignmentId_;
    StudentId studentId_;
    FileReference fileReference_;
    SubmittedAt submittedAt_;
    bool isOnTime_;
};

Submission createSubmission(
    SubmissionId id,
    const Assignment& assignment,
    StudentId studentId,
    FileReference fileReference,
    SubmittedAt submittedAt = SubmittedAt::now());

Submission rehydrateSubmission(
    SubmissionId id,
    AssignmentId assignmentId,
    StudentId studentId,
    FileReference fileReference,
    SubmittedAt submittedAt,
    bool isOnTime);