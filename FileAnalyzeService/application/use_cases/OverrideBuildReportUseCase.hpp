#pragma once

#include <string>

#include "../../domain/ports/IBuildReportRepository.hpp"
#include "../dtos/BuildReportDto.hpp"
#include "../ports/IPassphraseValidator.hpp"

struct OverrideBuildReportCommand {
    std::string teacherPassphrase;
    std::string submissionId;
    bool passed;
    std::string comment;
};

class OverrideBuildReportUseCase {
public:
    OverrideBuildReportUseCase(
        IBuildReportRepository& reportRepo,
        IPassphraseValidator& passphraseValidator);

    BuildReportDto execute(const OverrideBuildReportCommand& command);

private:
    IBuildReportRepository& reportRepo_;
    IPassphraseValidator& passphraseValidator_;
};