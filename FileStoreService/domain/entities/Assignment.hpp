#pragma once

#include "../value_objects/AssignmentName.hpp"
#include "../value_objects/BuildSystem.hpp"
#include "../value_objects/Id.hpp"
#include "../value_objects/Timestamp.hpp"

class Assignment {
public:
    const AssignmentId& id() const noexcept;
    const AssignmentName& name() const noexcept;
    const DueDate& dueDate() const noexcept;
    BuildSystem buildSystem() const noexcept;

    bool isDeadlinePassed(SubmittedAt submittedAt) const noexcept;

private:
    Assignment(
        AssignmentId id,
        AssignmentName name,
        DueDate dueDate,
        BuildSystem buildSystem);

    friend Assignment createAssignment(
        AssignmentId id,
        AssignmentName name,
        DueDate dueDate,
        BuildSystem buildSystem);

    friend Assignment rehydrateAssignment(
        AssignmentId id,
        AssignmentName name,
        DueDate dueDate,
        BuildSystem buildSystem);

    AssignmentId id_;
    AssignmentName name_;
    DueDate dueDate_;
    BuildSystem buildSystem_;
};

Assignment createAssignment(
    AssignmentId id,
    AssignmentName name,
    DueDate dueDate,
    BuildSystem buildSystem);

Assignment rehydrateAssignment(
    AssignmentId id,
    AssignmentName name,
    DueDate dueDate,
    BuildSystem buildSystem);