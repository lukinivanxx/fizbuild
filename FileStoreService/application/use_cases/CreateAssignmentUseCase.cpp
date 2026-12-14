#include "CreateAssignmentUseCase.hpp"

#include "../../domain/entities/Assignment.hpp"
#include "../ApplicationErrors.hpp"

CreateAssignmentUseCase::CreateAssignmentUseCase(
    IAssignmentRepository& assignmentRepo,
    IIdGenerator& idGenerator,
    IPassphraseValidator& passphraseValidator)
    : assignmentRepo_(assignmentRepo),
      idGenerator_(idGenerator),
      passphraseValidator_(passphraseValidator) {}

AssignmentDto CreateAssignmentUseCase::execute(const CreateAssignmentCommand& command) {
    if (!passphraseValidator_.isValidTeacherPassphrase(command.teacherPassphrase)) {
        throw InvalidTeacherPassphraseError();
    }

    Assignment assignment = createAssignment(
        AssignmentId(idGenerator_.nextId()),
        AssignmentName(command.name),
        DueDate(command.dueDate),
        BuildSystem::fromString(command.buildSystem));

    assignmentRepo_.save(assignment);
    return AssignmentDto::fromDomain(assignment);
}
