#pragma once

#include <chrono>
#include <string>

#include "../../domain/ports/IAssignmentRepository.hpp"
#include "../dtos/AssignmentDto.hpp"
#include "../ports/IIdGenerator.hpp"
#include "../ports/IPassphraseValidator.hpp"

struct CreateAssignmentCommand {
    std::string teacherPassphrase;
    std::string name;
    std::chrono::system_clock::time_point dueDate;
    std::string buildSystem;
};

class CreateAssignmentUseCase {
public:
    CreateAssignmentUseCase(
        IAssignmentRepository& assignmentRepo,
        IIdGenerator& idGenerator,
        IPassphraseValidator& passphraseValidator);

    AssignmentDto execute(const CreateAssignmentCommand& command);

private:
    IAssignmentRepository& assignmentRepo_;
    IIdGenerator& idGenerator_;
    IPassphraseValidator& passphraseValidator_;
};