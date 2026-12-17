#pragma once

#include <nlohmann/json.hpp>
#include <vector>

#include "../application/dtos/BuildReportDto.hpp"

nlohmann::json buildReportToJson(const BuildReportDto& dto);
nlohmann::json buildReportListToJson(const std::vector<BuildReportDto>& dtos);