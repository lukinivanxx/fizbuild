#include "AssignmentDto.hpp"

AssignmentDto AssignmentDto::fromDomain(const Assignment& assignment) {
    return AssignmentDto{
        assignment.id().value(),
        assignment.name().value(),
        assignment.dueDate().value(),
        assignment.buildSystem().toString()};
}