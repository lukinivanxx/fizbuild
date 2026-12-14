#pragma once

#include <optional>
#include <vector>

#include "../../domain/entities/Assignment.hpp"
#include "../../domain/ports/IAssignmentRepository.hpp"
#include "../../domain/value_objects/Id.hpp"
#include "SqliteDatabase.hpp"

class SqliteAssignmentRepository : public IAssignmentRepository {
public:
    explicit SqliteAssignmentRepository(SqliteDatabase& database);

    void save(const Assignment& assignment) override;
    std::optional<Assignment> findById(const AssignmentId& id) const override;
    std::vector<Assignment> findAll() const override;

private:
    SqliteDatabase& db_;
};