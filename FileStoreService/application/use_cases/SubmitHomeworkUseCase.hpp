#pragma once

#include <cstddef>
#include <span>
#include <string>
#include <string_view>

#include "../../domain/ports/IAssignmentRepository.hpp"
#include "../../domain/ports/IFileStorage.hpp"
#include "../../domain/ports/ISubmissionRepository.hpp"
#include "../dtos/SubmissionDto.hpp"
#include "../ports/IAnalysisTrigger.hpp"
#include "../ports/IIdGenerator.hpp"

struct SubmitHomeworkCommand {
    std::string assignmentId;
    std::string studentId;
    std::string_view originalFilename;
    std::span<const std::byte> fileContent;
};

class SubmitHomeworkUseCase {
public:
    SubmitHomeworkUseCase(
        const IAssignmentRepository& assignmentRepo,
        ISubmissionRepository& submissionRepo,
        IFileStorage& fileStorage,
        IIdGenerator& idGenerator,
        IAnalysisTrigger& analysisTrigger);

    SubmissionDto execute(const SubmitHomeworkCommand& command);

private:
    const IAssignmentRepository& assignmentRepo_;
    ISubmissionRepository& submissionRepo_;
    IFileStorage& fileStorage_;
    IIdGenerator& idGenerator_;
    IAnalysisTrigger& analysisTrigger_;
};