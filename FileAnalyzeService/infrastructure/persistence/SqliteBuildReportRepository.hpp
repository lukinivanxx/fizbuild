#pragma once

#include <optional>
#include <vector>

#include "../../domain/ports/IBuildReportRepository.hpp"
#include "SqliteDatabase.hpp"

class SqliteBuildReportRepository : public IBuildReportRepository {
public:
    explicit SqliteBuildReportRepository(SqliteDatabase& database);

    void save(const BuildReport& report) override;
    std::optional<BuildReport> findBySubmissionId(
        const SubmissionId& submissionId) const override;
    std::vector<BuildReport> findAll() const override;

private:
    SqliteDatabase& database_;
};