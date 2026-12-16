#pragma once

#include <chrono>
#include <optional>
#include <string>

#include "../../domain/entities/BuildReport.hpp"

struct BuildReportDto {
    std::string id;
    std::string submissionId;
    std::string buildSystem;
    bool passed;
    std::string details;
    std::chrono::system_clock::time_point analyzedAt;
    bool overridden;
    std::optional<std::string> overrideComment;
    std::optional<std::chrono::system_clock::time_point> overriddenAt;

    static BuildReportDto fromDomain(const BuildReport& report);
};