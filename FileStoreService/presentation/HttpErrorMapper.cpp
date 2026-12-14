#include "HttpErrorMapper.hpp"

#include <nlohmann/json.hpp>
#include <stdexcept>

#include "../application/ApplicationErrors.hpp"

namespace {
void sendJsonError(httplib::Response& res, int status, const std::string& message) {
    res.status = status;
    nlohmann::json body = {{"error", message}};
    res.set_content(body.dump(), "application/json");
}
} // namespace

void handleHttpErrors(
    httplib::Response& res,
    const std::function<void()>& action) {
    try {
        action();
    } catch (const InvalidTeacherPassphraseError& e) {
        sendJsonError(res, 401, e.what());
    } catch (const AssignmentNotFoundError& e) {
        sendJsonError(res, 404, e.what());
    } catch (const std::invalid_argument& e) {
        sendJsonError(res, 400, e.what());
    } catch (const nlohmann::json::exception& e) {
        sendJsonError(res, 400, std::string("Invalid JSON payload: ") + e.what());
    } catch (const AnalysisServiceUnavailableError& e) {
        sendJsonError(res, 502, e.what());
    } catch (const std::exception& e) {
        sendJsonError(res, 500, e.what());
    }
}