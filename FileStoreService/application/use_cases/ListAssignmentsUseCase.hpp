#pragma once

#include <vector>

#include "../../domain/ports/IAssignmentRepository.hpp"
#include "../dtos/AssignmentDto.hpp"

class ListAssignmentsUseCase {
public:
    explicit ListAssignmentsUseCase(const IAssignmentRepository& assignmentRepo);

    std::vector<AssignmentDto> execute() const;

private:
    const IAssignmentRepository& assignmentRepo_;
};
