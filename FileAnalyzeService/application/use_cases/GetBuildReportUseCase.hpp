#pragma once

#include <string>

#include "../../domain/ports/IBuildReportRepository.hpp"
#include "../dtos/BuildReportDto.hpp"

struct GetBuildReportQuery {
    std::string submissionId;
};

class GetBuildReportUseCase {
public:
    explicit GetBuildReportUseCase(const IBuildReportRepository& reportRepo);

    BuildReportDto execute(const GetBuildReportQuery& query) const;

private:
    const IBuildReportRepository& reportRepo_;
};