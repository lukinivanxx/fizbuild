#pragma once

#include <optional>
#include <vector>

#include "../entities/Submission.hpp"
#include "../value_objects/Id.hpp"

class ISubmissionRepository {
public:
    virtual ~ISubmissionRepository() = default;

    virtual void save(const Submission& submission) = 0;
    virtual std::optional<Submission> findById(const SubmissionId& id) const = 0;
    virtual std::vector<Submission> findByAssignmentId(const AssignmentId& assignmentId) const = 0;
    virtual std::vector<Submission> findByStudentId(const StudentId& studentId) const = 0;
    virtual std::vector<Submission> findAll() const = 0;
};
