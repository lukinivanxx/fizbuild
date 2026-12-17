#include "HttpErrorMapper.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>

#include "../application/ApplicationErrors.hpp"

void sendErrorResponse(httplib::Response& res, int statusCode, const std::string& message) {
    nlohmann::json body = {
        {"error", message},
        {"status", statusCode}};
    res.status = statusCode;
    res.set_content(body.dump(), "application/json");
}

void mapExceptionToHttpResponse(const std::exception& ex, httplib::Response& res) {
    if (dynamic_cast<const InvalidTeacherPassphraseError*>(&ex) != nullptr) {
        sendErrorResponse(res, 401, ex.what());
        return;
    }
    if (dynamic_cast<const ReportNotFoundError*>(&ex) != nullptr) {
        sendErrorResponse(res, 404, ex.what());
        return;
    }
    if (dynamic_cast<const std::invalid_argument*>(&ex) != nullptr ||
        dynamic_cast<const nlohmann::json::exception*>(&ex) != nullptr) {
        sendErrorResponse(res, 400, ex.what());
        return;
    }
    if (dynamic_cast<const ArtifactInspectionError*>(&ex) != nullptr) {
        sendErrorResponse(res, 500, ex.what());
        return;
    }

    sendErrorResponse(res, 500, std::string("Internal server error: ") + ex.what());
}