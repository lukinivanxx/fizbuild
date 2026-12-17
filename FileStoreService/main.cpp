#include <cstdlib>
#include <filesystem>
#include <httplib.h>
#include <iostream>
#include <memory>
#include <string>

#include "application/use_cases/CreateAssignmentUseCase.hpp"
#include "application/use_cases/GetAssignmentSubmissionsUseCase.hpp"
#include "application/use_cases/GetStudentSubmissionsUseCase.hpp"
#include "application/use_cases/ListAssignmentsUseCase.hpp"
#include "application/use_cases/SubmitHomeworkUseCase.hpp"
#include "infrastructure/analysis/HttpAnalysisTrigger.hpp"
#include "infrastructure/analysis/NoOpAnalysisTrigger.hpp"
#include "infrastructure/auth/ConfigPassphraseValidator.hpp"
#include "infrastructure/id/RandomIdGenerator.hpp"
#include "infrastructure/persistence/SqliteAssignmentRepository.hpp"
#include "infrastructure/persistence/SqliteDatabase.hpp"
#include "infrastructure/persistence/SqliteSubmissionRepository.hpp"
#include "infrastructure/storage/LocalVolumeFileStorage.hpp"
#include "presentation/AssignmentController.hpp"
#include "presentation/SubmissionController.hpp"

namespace {
std::string getEnvOrDefault(const char* key, const std::string& fallback) {
    if (const char* val = std::getenv(key); val != nullptr && *val != '\0') {
        return std::string(val);
    }
    return fallback;
}
} // namespace

int main() {
    try {
        const std::string host = getEnvOrDefault("FILESTORE_HOST", "0.0.0.0");
        const int port = std::stoi(getEnvOrDefault("FILESTORE_PORT", "8081"));
        const std::string dbPath = getEnvOrDefault("FILESTORE_DB_PATH", "./data/filestore.db");
        const std::string storageDir = getEnvOrDefault("FILESTORE_STORAGE_DIR", "./data/artifacts");
        const std::string teacherPassphrase = getEnvOrDefault("TEACHER_PASSPHRASE", "secret-teacher-pass");
        const std::string analyzeHost = getEnvOrDefault("FILEANALYZE_HOST", "127.0.0.1");
        const int analyzePort = std::stoi(getEnvOrDefault("FILEANALYZE_PORT", "8082"));
        const bool useNoOp = getEnvOrDefault("USE_NOOP_ANALYSIS", "0") == "1";

        // Ensure database parent directory exists
        std::filesystem::path dbFile(dbPath);
        if (dbFile.has_parent_path()) {
            std::filesystem::create_directories(dbFile.parent_path());
        }

        // 1. Infrastructure Layer
        SqliteDatabase database(dbPath);
        SqliteAssignmentRepository assignmentRepo(database);
        SqliteSubmissionRepository submissionRepo(database);

        RandomIdGenerator idGenerator;
        LocalVolumeFileStorage fileStorage(storageDir, idGenerator);
        ConfigPassphraseValidator passphraseValidator(teacherPassphrase);

        std::unique_ptr<IAnalysisTrigger> analysisTrigger;
        if (useNoOp) {
            analysisTrigger = std::make_unique<NoOpAnalysisTrigger>();
        } else {
            analysisTrigger = std::make_unique<HttpAnalysisTrigger>(
                analyzeHost,
                analyzePort,
                storageDir);
        }

        // 2. Application Layer (Use Cases)
        CreateAssignmentUseCase createAssignmentUseCase(
            assignmentRepo,
            idGenerator,
            passphraseValidator);
        ListAssignmentsUseCase listAssignmentsUseCase(assignmentRepo);
        SubmitHomeworkUseCase submitHomeworkUseCase(
            assignmentRepo,
            submissionRepo,
            fileStorage,
            idGenerator,
            *analysisTrigger);
        GetStudentSubmissionsUseCase getStudentSubmissionsUseCase(submissionRepo);
        GetAssignmentSubmissionsUseCase getAssignmentSubmissionsUseCase(
            assignmentRepo,
            submissionRepo,
            passphraseValidator);

        // 3. Presentation Layer
        httplib::Server server;

        // Basic CORS headers so Swagger UI / local frontend can call endpoints directly
        server.set_default_headers({
            {"Access-Control-Allow-Origin", "*"},
            {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"},
            {"Access-Control-Allow-Headers", "Content-Type, X-Teacher-Passphrase"}});

        server.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
            res.status = 204;
        });

        server.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
            res.status = 200;
            res.set_content(R"({"status":"ok","service":"FileStoreService"})", "application/json");
        });

        AssignmentController assignmentController(
            createAssignmentUseCase,
            listAssignmentsUseCase);
        SubmissionController submissionController(
            submitHomeworkUseCase,
            getStudentSubmissionsUseCase,
            getAssignmentSubmissionsUseCase);

        assignmentController.registerRoutes(server);
        submissionController.registerRoutes(server);

        std::cout << "FileStoreService listening on http://" << host << ":" << port << "\n"
                  << "  SQLite DB:       " << dbPath << "\n"
                  << "  Storage Dir:     " << storageDir << "\n"
                  << "  Analyze Target:  " << (useNoOp ? "NoOp" : ("http://" + analyzeHost + ":" + std::to_string(analyzePort))) << "\n";

        if (!server.listen(host, port)) {
            std::cerr << "Error: Failed to bind to " << host << ":" << port << "\n";
            return 1;
        }
    } catch (const std::exception& ex) {
        std::cerr << "Fatal startup error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
