#pragma once

#include <string>
#include <vector>

#include "../../domain/ports/IBuildReportRepository.hpp"
#include "../dtos/BuildReportDto.hpp"
#include "../ports/IPassphraseValidator.hpp"

struct ListBuildReportsQuery {
    std::string teacherPassphrase;
};

class ListBuildReportsUseCase {
public:
    ListBuildReportsUseCase(
        const IBuildReportRepository& reportRepo,
        const IPassphraseValidator& passphraseValidator);

    std::vector<BuildReportDto> execute(const ListBuildReportsQuery& query) const;

private:
    const IBuildReportRepository& reportRepo_;
    const IPassphraseValidator& passphraseValidator_;
};