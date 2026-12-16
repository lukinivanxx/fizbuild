#pragma once

#include <optional>
#include <vector>

#include "../entities/BuildReport.hpp"
#include "../value_objects/Id.hpp"

class IBuildReportRepository {
public:
    virtual ~IBuildReportRepository() = default;

    virtual void save(const BuildReport& report) = 0;
    virtual std::optional<BuildReport> findBySubmissionId(
        const SubmissionId& submissionId) const = 0;
    virtual std::vector<BuildReport> findAll() const = 0;
};