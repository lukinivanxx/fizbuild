#include "HttpAnalysisTrigger.hpp"

#include <httplib.h>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <utility>

#include "../../application/ApplicationErrors.hpp"

HttpAnalysisTrigger::HttpAnalysisTrigger(
    std::string host,
    int port,
    std::filesystem::path artifactsDirectory,
    int timeoutSeconds)
    : host_(std::move(host)),
      port_(port),
      timeoutSeconds_(timeoutSeconds) {
    if (host_.empty()) {
        throw std::invalid_argument("Analysis service host cannot be empty");
    }
    if (port_ <= 0 || port_ > 65535) {
        throw std::invalid_argument("Analysis service port is out of range");
    }
    std::filesystem::create_directories(artifactsDirectory);
    canonicalArtifactsDir_ = std::filesystem::weakly_canonical(artifactsDirectory).string();
}

AnalysisTriggerResult HttpAnalysisTrigger::triggerAnalysis(
    const Submission& submission,
    BuildSystem expectedBuildSystem) {
    httplib::Client client(host_, port_);
    client.set_connection_timeout(3, 0);
    client.set_read_timeout(timeoutSeconds_, 0);
    client.set_write_timeout(5, 0);

    const nlohmann::json requestBody = {
        {"submissionId", submission.id().value()},
        {"artifactsDirectory", canonicalArtifactsDir_},
        {"fileReference", submission.fileReference().value()},
        {"expectedBuildSystem", expectedBuildSystem.toString()}};

    const auto res = client.Post("/api/analyses", requestBody.dump(), "application/json");
    if (!res) {
        throw AnalysisServiceUnavailableError(
            "FileAnalyzeService is unreachable (" + httplib::to_string(res.error()) + ")");
    }

    if (res->status >= 500) {
        throw AnalysisServiceUnavailableError(
            "FileAnalyzeService returned HTTP " + std::to_string(res->status));
    }

    if (res->status != 201 && res->status != 200) {
        throw AnalysisServiceUnavailableError(
            "Unexpected response from FileAnalyzeService (HTTP " +
            std::to_string(res->status) + "): " + res->body);
    }

    const auto json = nlohmann::json::parse(res->body, nullptr, false);
    if (json.is_discarded() || !json.is_object()) {
        throw AnalysisServiceUnavailableError(
            "Invalid JSON payload returned by FileAnalyzeService");
    }

    const bool passed = json.value("passed", false);
    const std::string details =
        json.value("details", "Analysis completed without details.");

    return AnalysisTriggerResult{
        true,
        passed ? "passed" : "failed",
        details};
}
