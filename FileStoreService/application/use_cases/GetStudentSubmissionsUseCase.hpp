#pragma once

#include <string>
#include <vector>

#include "../../domain/ports/ISubmissionRepository.hpp"
#include "../dtos/SubmissionDto.hpp"

struct GetStudentSubmissionsQuery {
    std::string studentId;
};

class GetStudentSubmissionsUseCase {
public:
    explicit GetStudentSubmissionsUseCase(const ISubmissionRepository& submissionRepo);

    std::vector<SubmissionDto> execute(const GetStudentSubmissionsQuery& query) const;

private:
    const ISubmissionRepository& submissionRepo_;
};
