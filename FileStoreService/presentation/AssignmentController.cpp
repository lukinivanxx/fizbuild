#include "AssignmentController.hpp"

#include <nlohmann/json.hpp>

#include "HttpErrorMapper.hpp"
#include "JsonSerializers.hpp"

AssignmentController::AssignmentController(
    CreateAssignmentUseCase& createUseCase,
    ListAssignmentsUseCase& listUseCase)
    : createUseCase_(createUseCase),
      listUseCase_(listUseCase) {}

void AssignmentController::registerRoutes(httplib::Server& server) {
    server.Post("/api/assignments", [this](const httplib::Request& req, httplib::Response& res) {
        handleHttpErrors(res, [&]() {
            auto body = nlohmann::json::parse(req.body);

            std::string passphrase = req.has_header("X-Teacher-Passphrase")
                                         ? req.get_header_value("X-Teacher-Passphrase")
                                         : body.value("teacherPassphrase", "");

            CreateAssignmentCommand cmd{
                .teacherPassphrase = std::move(passphrase),
                .name = body.at("name").get<std::string>(),
                .dueDate = parseIso8601Utc(body.at("dueDate").get<std::string>()),
                .buildSystem = body.at("buildSystem").get<std::string>()};

            AssignmentDto created = createUseCase_.execute(cmd);
            res.status = 201;
            res.set_content(toJson(created).dump(), "application/json");
        });
    });

    server.Get("/api/assignments", [this](const httplib::Request&, httplib::Response& res) {
        handleHttpErrors(res, [&]() {
            auto list = listUseCase_.execute();
            nlohmann::json arr = nlohmann::json::array();
            for (const auto& item : list) {
                arr.push_back(toJson(item));
            }
            res.status = 200;
            res.set_content(arr.dump(), "application/json");
        });
    });
}