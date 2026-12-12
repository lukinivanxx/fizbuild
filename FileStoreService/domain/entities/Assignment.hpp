#pragma once

#include "../value_objects/AssignmentName.hpp"
#include "../value_objects/BuildSystem.hpp"
#include "../value_objects/Id.hpp"
#include "../value_objects/Timestamp.hpp"

class Assignment {
public:
    // Factory for creating a brand-new assignment (enforces future dueDate)
    static Assignment create(
        AssignmentId id,
        AssignmentName name,
        DueDate dueDate,
        BuildSystem buildSystem);

    // Constructor for rehydrating an existing assignment from persistence
    Assignment(
        AssignmentId id,
        AssignmentName name,
        DueDate dueDate,
        BuildSystem buildSystem);

    const AssignmentId& id() const noexcept;
    const AssignmentName& name() const noexcept;
    const DueDate& dueDate() const noexcept;
    BuildSystem buildSystem() const noexcept;

    bool isDeadlinePassed(SubmittedAt submittedAt) const noexcept;

private:
    AssignmentId id_;
    AssignmentName name_;
    DueDate dueDate_;
    BuildSystem buildSystem_;
};
