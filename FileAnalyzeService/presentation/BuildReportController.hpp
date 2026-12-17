#pragma once

#include <httplib.h>

#include "../application/use_cases/AnalyzeSubmissionUseCase.hpp"
#include "../application/use_cases/GetBuildReportUseCase.hpp"
#include "../application/use_cases/ListBuildReportsUseCase.hpp"
#include "../application/use_cases/OverrideBuildReportUseCase.hpp"

class BuildReportController {
public:
    BuildReportController(
        AnalyzeSubmissionUseCase& analyzeUseCase,
        GetBuildReportUseCase& getReportUseCase,
        OverrideBuildReportUseCase& overrideUseCase,
        ListBuildReportsUseCase& listReportsUseCase);

    void registerRoutes(httplib::Server& server);

private:
    AnalyzeSubmissionUseCase& analyzeUseCase_;
    GetBuildReportUseCase& getReportUseCase_;
    OverrideBuildReportUseCase& overrideUseCase_;
    ListBuildReportsUseCase& listReportsUseCase_;
};