#include "GetAssignmentSubmissionsUseCase.hpp"

#include "../../domain/value_objects/Id.hpp"
#include "../ApplicationErrors.hpp"

GetAssignmentSubmissionsUseCase::GetAssignmentSubmissionsUseCase(
    const IAssignmentRepository& assignmentRepo,
    const ISubmissionRepository& submissionRepo,
    const IPassphraseValidator& passphraseValidator)
    : assignmentRepo_(assignmentRepo),
      submissionRepo_(submissionRepo),
      passphraseValidator_(passphraseValidator) {}

std::vector<SubmissionDto> GetAssignmentSubmissionsUseCase::execute(
    const GetAssignmentSubmissionsQuery& query) const {
    if (!passphraseValidator_.isValidTeacherPassphrase(query.teacherPassphrase)) {
        throw InvalidTeacherPassphraseError();
    }

    AssignmentId assignmentId(query.assignmentId);
    if (!assignmentRepo_.findById(assignmentId).has_value()) {
        throw AssignmentNotFoundError(query.assignmentId);
    }

    const auto submissions = submissionRepo_.findByAssignmentId(assignmentId);

    std::vector<SubmissionDto> result;
    result.reserve(submissions.size());

    for (const auto& submission : submissions) {
        result.push_back(SubmissionDto::fromDomain(submission));
    }

    return result;
}