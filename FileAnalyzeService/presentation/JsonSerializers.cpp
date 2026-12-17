#include "JsonSerializers.hpp"

#include <chrono>
#include <cstdio>
#include <ctime>
#include <string>

namespace {
std::string formatIso8601Utc(std::chrono::system_clock::time_point tp) {
    const std::time_t rawTime = std::chrono::system_clock::to_time_t(tp);
    std::tm utcTm{};
    gmtime_r(&rawTime, &utcTm);

    char buf[32]{};
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", &utcTm);
    return std::string(buf);
}
}  // namespace

nlohmann::json buildReportToJson(const BuildReportDto& dto) {
    nlohmann::json j = {
        {"id", dto.id},
        {"submissionId", dto.submissionId},
        {"buildSystem", dto.buildSystem},
        {"passed", dto.passed},
        {"details", dto.details},
        {"analyzedAt", formatIso8601Utc(dto.analyzedAt)},
        {"overridden", dto.overridden}};

    if (dto.overrideComment.has_value()) {
        j["overrideComment"] = *dto.overrideComment;
    } else {
        j["overrideComment"] = nullptr;
    }

    if (dto.overriddenAt.has_value()) {
        j["overriddenAt"] = formatIso8601Utc(*dto.overriddenAt);
    } else {
        j["overriddenAt"] = nullptr;
    }

    return j;
}

nlohmann::json buildReportListToJson(const std::vector<BuildReportDto>& dtos) {
    nlohmann::json arr = nlohmann::json::array();
    for (const auto& dto : dtos) {
        arr.push_back(buildReportToJson(dto));
    }
    return arr;
}