#include "ListAssignmentsUseCase.hpp"

ListAssignmentsUseCase::ListAssignmentsUseCase(const IAssignmentRepository& assignmentRepo)
    : assignmentRepo_(assignmentRepo) {}

std::vector<AssignmentDto> ListAssignmentsUseCase::execute() const {
    const auto assignments = assignmentRepo_.findAll();

    std::vector<AssignmentDto> result;
    result.reserve(assignments.size());

    for (const auto& assignment : assignments) {
        result.push_back(AssignmentDto::fromDomain(assignment));
    }

    return result;
}
