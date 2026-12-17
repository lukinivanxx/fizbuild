#include "BuildReportController.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

#include "HttpErrorMapper.hpp"
#include "JsonSerializers.hpp"

BuildReportController::BuildReportController(
    AnalyzeSubmissionUseCase& analyzeUseCase,
    GetBuildReportUseCase& getReportUseCase,
    OverrideBuildReportUseCase& overrideUseCase,
    ListBuildReportsUseCase& listReportsUseCase)
    : analyzeUseCase_(analyzeUseCase),
      getReportUseCase_(getReportUseCase),
      overrideUseCase_(overrideUseCase),
      listReportsUseCase_(listReportsUseCase) {}

void BuildReportController::registerRoutes(httplib::Server& server) {
    // POST /api/analyses
    server.Post("/api/analyses", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            const auto body = nlohmann::json::parse(req.body);
            if (!body.contains("submissionId") || !body["submissionId"].is_string() ||
                !body.contains("artifactsDirectory") || !body["artifactsDirectory"].is_string() ||
                !body.contains("fileReference") || !body["fileReference"].is_string() ||
                !body.contains("expectedBuildSystem") || !body["expectedBuildSystem"].is_string()) {
                throw std::invalid_argument(
                    "Request must contain string fields: submissionId, artifactsDirectory, "
                    "fileReference, expectedBuildSystem");
            }

            AnalyzeSubmissionCommand cmd{
                body.at("submissionId").get<std::string>(),
                body.at("artifactsDirectory").get<std::string>(),
                body.at("fileReference").get<std::string>(),
                body.at("expectedBuildSystem").get<std::string>()};

            const BuildReportDto dto = analyzeUseCase_.execute(cmd);
            res.status = 201;
            res.set_content(buildReportToJson(dto).dump(), "application/json");
        } catch (const std::exception& ex) {
            mapExceptionToHttpResponse(ex, res);
        }
    });

    // GET /api/submissions/<submissionId>/report
    server.Get(
        R"(/api/submissions/([^/]+)/report)",
        [this](const httplib::Request& req, httplib::Response& res) {
            try {
                const std::string submissionId = req.matches[1].str();
                const BuildReportDto dto =
                    getReportUseCase_.execute(GetBuildReportQuery{submissionId});
                res.status = 200;
                res.set_content(buildReportToJson(dto).dump(), "application/json");
            } catch (const std::exception& ex) {
                mapExceptionToHttpResponse(ex, res);
            }
        });

    // PATCH /api/submissions/<submissionId>/report/override
    server.Patch(
        R"(/api/submissions/([^/]+)/report/override)",
        [this](const httplib::Request& req, httplib::Response& res) {
            try {
                const std::string passphrase = req.get_header_value("X-Teacher-Passphrase");
                const std::string submissionId = req.matches[1].str();

                const auto body = nlohmann::json::parse(req.body);
                if (!body.contains("passed") || !body["passed"].is_boolean() ||
                    !body.contains("comment") || !body["comment"].is_string()) {
                    throw std::invalid_argument(
                        "Request must contain boolean 'passed' and string 'comment'");
                }

                OverrideBuildReportCommand cmd{
                    passphrase,
                    submissionId,
                    body.at("passed").get<bool>(),
                    body.at("comment").get<std::string>()};

                const BuildReportDto dto = overrideUseCase_.execute(cmd);
                res.status = 200;
                res.set_content(buildReportToJson(dto).dump(), "application/json");
            } catch (const std::exception& ex) {
                mapExceptionToHttpResponse(ex, res);
            }
        });

    // GET /api/reports (teacher overview)
    server.Get("/api/reports", [this](const httplib::Request& req, httplib::Response& res) {
        try {
            const std::string passphrase = req.get_header_value("X-Teacher-Passphrase");
            const auto dtos =
                listReportsUseCase_.execute(ListBuildReportsQuery{passphrase});
            res.status = 200;
            res.set_content(buildReportListToJson(dtos).dump(), "application/json");
        } catch (const std::exception& ex) {
            mapExceptionToHttpResponse(ex, res);
        }
    });
}