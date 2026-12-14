#include "Assignment.hpp"

#include <stdexcept>
#include <utility>

Assignment createAssignment(
    AssignmentId id,
    AssignmentName name,
    DueDate dueDate,
    BuildSystem buildSystem) {
    if (dueDate.value() <= DueDate::Clock::now()) {
        throw std::invalid_argument("Assignment due date must be in the future");
    }
    return Assignment(
        std::move(id),
        std::move(name),
        dueDate,
        buildSystem);
}

Assignment rehydrateAssignment(
    AssignmentId id,
    AssignmentName name,
    DueDate dueDate,
    BuildSystem buildSystem) {
    return Assignment(
        std::move(id),
        std::move(name),
        dueDate,
        buildSystem);
}

Assignment::Assignment(
    AssignmentId id,
    AssignmentName name,
    DueDate dueDate,
    BuildSystem buildSystem)
    : id_(std::move(id)),
      name_(std::move(name)),
      dueDate_(dueDate),
      buildSystem_(buildSystem) {}

const AssignmentId& Assignment::id() const noexcept {
    return id_;
}

const AssignmentName& Assignment::name() const noexcept {
    return name_;
}

const DueDate& Assignment::dueDate() const noexcept {
    return dueDate_;
}

BuildSystem Assignment::buildSystem() const noexcept {
    return buildSystem_;
}

bool Assignment::isDeadlinePassed(SubmittedAt submittedAt) const noexcept {
    return submittedAt.value() > dueDate_.value();
}
