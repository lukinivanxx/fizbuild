// FileAnalyzeService/main.cpp
#include <cstdlib>
#include <filesystem>
#include <httplib.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

#include "application/use_cases/AnalyzeSubmissionUseCase.hpp"
#include "application/use_cases/GetBuildReportUseCase.hpp"
#include "application/use_cases/ListBuildReportsUseCase.hpp"
#include "application/use_cases/OverrideBuildReportUseCase.hpp"
#include "infrastructure/auth/ConfigPassphraseValidator.hpp"
#include "infrastructure/id/RandomIdGenerator.hpp"
#include "infrastructure/inspector/ShellArtifactInspector.hpp"
#include "infrastructure/persistence/SqliteBuildReportRepository.hpp"
#include "infrastructure/persistence/SqliteDatabase.hpp"
#include "presentation/BuildReportController.hpp"

namespace {
std::string getEnvOrDefault(const char* name, const std::string& fallback) {
    const char* val = std::getenv(name);
    if (val != nullptr && val[0] != '\0') {
        return std::string(val);
    }
    return fallback;
}

std::filesystem::path resolveVerifyScriptPath(const char* argv0) {
    const std::string envPath = getEnvOrDefault("VERIFY_SCRIPT_PATH", "");
    if (!envPath.empty()) {
        return std::filesystem::weakly_canonical(envPath);
    }

    const std::filesystem::path cwdCandidate =
        std::filesystem::current_path() / "scripts" / "verify_build.sh";
    if (std::filesystem::exists(cwdCandidate)) {
        return std::filesystem::weakly_canonical(cwdCandidate);
    }

    const std::filesystem::path exeDir =
        std::filesystem::weakly_canonical(argv0).parent_path();
    const std::filesystem::path parentCandidate =
        exeDir.parent_path() / "scripts" / "verify_build.sh";
    if (std::filesystem::exists(parentCandidate)) {
        return std::filesystem::weakly_canonical(parentCandidate);
    }

    return cwdCandidate;
}
}  // namespace

int main(int argc, char* argv[]) {
    try {
        const std::string host = getEnvOrDefault("HOST", "0.0.0.0");
        const int port = std::stoi(getEnvOrDefault("PORT", "8082"));
        const std::string dbPath = getEnvOrDefault("DB_PATH", "./data/fileanalyze.db");
        const std::string teacherPassphrase =
            getEnvOrDefault("TEACHER_PASSPHRASE", "secret-teacher-pass");
        const int buildTimeoutSec =
            std::stoi(getEnvOrDefault("BUILD_TIMEOUT_SECONDS", "30"));

        const std::filesystem::path verifyScriptPath =
            resolveVerifyScriptPath(argc > 0 ? argv[0] : "./FileAnalyzeService");

        SqliteDatabase database(dbPath);
        SqliteBuildReportRepository reportRepo(database);
        ShellArtifactInspector artifactInspector(verifyScriptPath, buildTimeoutSec);
        RandomIdGenerator idGenerator;
        ConfigPassphraseValidator passphraseValidator(teacherPassphrase);

        AnalyzeSubmissionUseCase analyzeUseCase(reportRepo, artifactInspector, idGenerator);
        GetBuildReportUseCase getReportUseCase(reportRepo);
        OverrideBuildReportUseCase overrideUseCase(reportRepo, passphraseValidator);
        ListBuildReportsUseCase listReportsUseCase(reportRepo, passphraseValidator);

        BuildReportController reportController(
            analyzeUseCase, getReportUseCase, overrideUseCase, listReportsUseCase);

        httplib::Server server;

        // CORS headers for browser frontend / Swagger UI
        server.set_pre_routing_handler([](const httplib::Request& req, httplib::Response& res) {
            res.set_header("Access-Control-Allow-Origin", "*");
            res.set_header("Access-Control-Allow-Methods", "GET, POST, PATCH, OPTIONS");
            res.set_header("Access-Control-Allow-Headers", "Content-Type, X-Teacher-Passphrase");
            if (req.method == "OPTIONS") {
                res.status = 204;
                return httplib::Server::HandlerResponse::Handled;
            }
            return httplib::Server::HandlerResponse::Unhandled;
        });

        server.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
            nlohmann::json health = {
                {"service", "FileAnalyzeService"},
                {"status", "ok"}};
            res.status = 200;
            res.set_content(health.dump(), "application/json");
        });

        reportController.registerRoutes(server);

        std::cout << "FileAnalyzeService listening on " << host << ":" << port
                  << " (script: " << verifyScriptPath << ")" << std::endl;

        if (!server.listen(host, port)) {
            std::cerr << "Failed to bind FileAnalyzeService on " << host << ":" << port
                      << std::endl;
            return 1;
        }
    } catch (const std::exception& ex) {
        std::cerr << "Fatal startup error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}