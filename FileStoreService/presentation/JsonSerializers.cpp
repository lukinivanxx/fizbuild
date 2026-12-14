#include "JsonSerializers.hpp"

#include <format>
#include <sstream>
#include <stdexcept>

std::chrono::system_clock::time_point parseIso8601Utc(const std::string& isoString) {
    std::istringstream iss(isoString);
    std::chrono::sys_time<std::chrono::seconds> parsed;
    iss >> std::chrono::parse("%FT%TZ", parsed);
    if (iss.fail()) {
        throw std::invalid_argument(
            "Invalid timestamp format (expected ISO-8601 UTC, e.g. 2026-12-20T23:59:59Z)");
    }
    return std::chrono::time_point_cast<std::chrono::system_clock::duration>(parsed);
}

std::string formatIso8601Utc(std::chrono::system_clock::time_point tp) {
    auto secs = std::chrono::floor<std::chrono::seconds>(tp);
    return std::format("{:%FT%TZ}", secs);
}

nlohmann::json toJson(const AssignmentDto& dto) {
    return nlohmann::json{
        {"id", dto.id},
        {"name", dto.name},
        {"dueDate", formatIso8601Utc(dto.dueDate)},
        {"buildSystem", dto.buildSystem}};
}

nlohmann::json toJson(const SubmissionDto& dto) {
    nlohmann::json j{
        {"id", dto.id},
        {"assignmentId", dto.assignmentId},
        {"studentId", dto.studentId},
        {"fileReference", dto.fileReference},
        {"submittedAt", formatIso8601Utc(dto.submittedAt)},
        {"isOnTime", dto.isOnTime}};

    if (dto.analysis.has_value()) {
        j["analysis"] = nlohmann::json{
            {"triggered", dto.analysis->triggered},
            {"status", dto.analysis->status},
            {"message", dto.analysis->message}};
    }
    return j;
}