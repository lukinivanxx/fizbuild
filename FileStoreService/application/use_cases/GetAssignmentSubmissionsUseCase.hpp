#pragma once

#include <string>
#include <vector>

#include "../../domain/ports/IAssignmentRepository.hpp"
#include "../../domain/ports/ISubmissionRepository.hpp"
#include "../dtos/SubmissionDto.hpp"
#include "../ports/IPassphraseValidator.hpp"

struct GetAssignmentSubmissionsQuery {
    std::string teacherPassphrase;
    std::string assignmentId;
};

class GetAssignmentSubmissionsUseCase {
public:
    GetAssignmentSubmissionsUseCase(
        const IAssignmentRepository& assignmentRepo,
        const ISubmissionRepository& submissionRepo,
        const IPassphraseValidator& passphraseValidator);

    std::vector<SubmissionDto> execute(const GetAssignmentSubmissionsQuery& query) const;

private:
    const IAssignmentRepository& assignmentRepo_;
    const ISubmissionRepository& submissionRepo_;
    const IPassphraseValidator& passphraseValidator_;
};