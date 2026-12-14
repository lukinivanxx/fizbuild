#include "SubmissionController.hpp"

#include <cstddef>
#include <nlohmann/json.hpp>
#include <span>
#include <stdexcept>

#include "HttpErrorMapper.hpp"
#include "JsonSerializers.hpp"

SubmissionController::SubmissionController(
    SubmitHomeworkUseCase& submitUseCase,
    GetStudentSubmissionsUseCase& studentSubmissionsUseCase,
    GetAssignmentSubmissionsUseCase& assignmentSubmissionsUseCase)
    : submitUseCase_(submitUseCase),
      studentSubmissionsUseCase_(studentSubmissionsUseCase),
      assignmentSubmissionsUseCase_(assignmentSubmissionsUseCase) {}

void SubmissionController::registerRoutes(httplib::Server& server) {
    server.Post(
        R"(/api/assignments/([^/]+)/submissions)",
        [this](const httplib::Request& req, httplib::Response& res) {
            handleHttpErrors(res, [&]() {
                std::string assignmentId = req.matches[1];

                if (!req.is_multipart_form_data()) {
                    throw std::invalid_argument("Expected multipart/form-data request");
                }
                if (!req.has_file("studentId") || !req.has_file("file")) {
                    throw std::invalid_argument("Missing required 'studentId' or 'file' form field");
                }

                const auto& studentField = req.get_file_value("studentId");
                const auto& fileField = req.get_file_value("file");

                auto bytes = std::as_bytes(std::span(fileField.content));

                SubmitHomeworkCommand cmd{
                    .assignmentId = std::move(assignmentId),
                    .studentId = studentField.content,
                    .originalFilename = fileField.filename,
                    .fileContent = bytes};

                SubmissionDto created = submitUseCase_.execute(cmd);
                res.status = 201;
                res.set_content(toJson(created).dump(), "application/json");
            });
        });

    server.Get(
        R"(/api/students/([^/]+)/submissions)",
        [this](const httplib::Request& req, httplib::Response& res) {
            handleHttpErrors(res, [&]() {
                GetStudentSubmissionsQuery query{.studentId = req.matches[1]};
                auto list = studentSubmissionsUseCase_.execute(query);

                nlohmann::json arr = nlohmann::json::array();
                for (const auto& item : list) {
                    arr.push_back(toJson(item));
                }
                res.status = 200;
                res.set_content(arr.dump(), "application/json");
            });
        });

    server.Get(
        R"(/api/assignments/([^/]+)/submissions)",
        [this](const httplib::Request& req, httplib::Response& res) {
            handleHttpErrors(res, [&]() {
                GetAssignmentSubmissionsQuery query{
                    .teacherPassphrase = req.get_header_value("X-Teacher-Passphrase"),
                    .assignmentId = req.matches[1]};
                auto list = assignmentSubmissionsUseCase_.execute(query);

                nlohmann::json arr = nlohmann::json::array();
                for (const auto& item : list) {
                    arr.push_back(toJson(item));
                }
                res.status = 200;
                res.set_content(arr.dump(), "application/json");
            });
        });
}