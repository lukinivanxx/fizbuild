#pragma once

#include <optional>
#include <vector>

#include "../entities/Assignment.hpp"
#include "../value_objects/Id.hpp"

class IAssignmentRepository {
public:
    virtual ~IAssignmentRepository() = default;

    virtual void save(const Assignment& assignment) = 0;
    virtual std::optional<Assignment> findById(const AssignmentId& id) const = 0;
    virtual std::vector<Assignment> findAll() const = 0;
};
