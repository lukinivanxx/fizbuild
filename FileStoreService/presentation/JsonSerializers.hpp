#pragma once

#include <chrono>
#include <nlohmann/json.hpp>
#include <string>

#include "../application/dtos/AssignmentDto.hpp"
#include "../application/dtos/SubmissionDto.hpp"

std::chrono::system_clock::time_point parseIso8601Utc(const std::string& isoString);
std::string formatIso8601Utc(std::chrono::system_clock::time_point tp);

nlohmann::json toJson(const AssignmentDto& dto);
nlohmann::json toJson(const SubmissionDto& dto);