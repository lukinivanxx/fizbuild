#pragma once

#include <optional>
#include <vector>

#include "../../domain/entities/Submission.hpp"
#include "../../domain/ports/ISubmissionRepository.hpp"
#include "../../domain/value_objects/Id.hpp"
#include "SqliteDatabase.hpp"

class SqliteSubmissionRepository : public ISubmissionRepository {
public:
    explicit SqliteSubmissionRepository(SqliteDatabase& database);

    void save(const Submission& submission) override;
    std::optional<Submission> findById(const SubmissionId& id) const override;
    std::vector<Submission> findByAssignmentId(const AssignmentId& assignmentId) const override;
    std::vector<Submission> findByStudentId(const StudentId& studentId) const override;
    std::vector<Submission> findAll() const override;

private:
    SqliteDatabase& db_;
};