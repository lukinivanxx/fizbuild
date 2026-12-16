#include "SqliteBuildReportRepository.hpp"

#include <chrono>
#include <cstdint>
#include <sqlite3.h>
#include <stdexcept>
#include <string>

namespace {
class StatementGuard {
public:
    explicit StatementGuard(sqlite3_stmt* stmt) noexcept : stmt_(stmt) {}
    ~StatementGuard() {
        if (stmt_ != nullptr) {
            sqlite3_finalize(stmt_);
        }
    }
    sqlite3_stmt* get() const noexcept { return stmt_; }

private:
    sqlite3_stmt* stmt_;
};

std::int64_t toEpochSeconds(std::chrono::system_clock::time_point tp) {
    return std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
}

std::chrono::system_clock::time_point fromEpochSeconds(std::int64_t seconds) {
    return std::chrono::system_clock::time_point(std::chrono::seconds(seconds));
}

BuildReport mapRow(sqlite3_stmt* stmt) {
    const char* idRaw = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
    const char* subIdRaw = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
    const char* buildSysRaw = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
    const bool passed = sqlite3_column_int(stmt, 3) != 0;
    const char* detailsRaw = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
    const std::int64_t analyzedSec = sqlite3_column_int64(stmt, 5);
    const bool overridden = sqlite3_column_int(stmt, 6) != 0;

    std::optional<std::string> overrideComment;
    if (sqlite3_column_type(stmt, 7) != SQLITE_NULL) {
        const char* commentRaw = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7));
        if (commentRaw != nullptr) {
            overrideComment = std::string(commentRaw);
        }
    }

    std::optional<OverriddenAt> overriddenAt;
    if (sqlite3_column_type(stmt, 8) != SQLITE_NULL) {
        const std::int64_t overriddenSec = sqlite3_column_int64(stmt, 8);
        overriddenAt = OverriddenAt(fromEpochSeconds(overriddenSec));
    }

    return rehydrateBuildReport(
        ReportId(idRaw ? idRaw : ""),
        SubmissionId(subIdRaw ? subIdRaw : ""),
        BuildSystem::fromString(buildSysRaw ? buildSysRaw : ""),
        passed,
        detailsRaw ? detailsRaw : "",
        AnalyzedAt(fromEpochSeconds(analyzedSec)),
        overridden,
        std::move(overrideComment),
        overriddenAt);
}
}  // namespace

SqliteBuildReportRepository::SqliteBuildReportRepository(SqliteDatabase& database)
    : database_(database) {
    std::lock_guard<std::mutex> lock(database_.mutex());
    database_.execute(
        "CREATE TABLE IF NOT EXISTS build_reports ("
        "  id TEXT PRIMARY KEY,"
        "  submission_id TEXT NOT NULL UNIQUE,"
        "  build_system TEXT NOT NULL,"
        "  passed INTEGER NOT NULL,"
        "  details TEXT NOT NULL,"
        "  analyzed_at INTEGER NOT NULL,"
        "  overridden INTEGER NOT NULL DEFAULT 0,"
        "  override_comment TEXT,"
        "  overridden_at INTEGER"
        ");");
}

void SqliteBuildReportRepository::save(const BuildReport& report) {
    std::lock_guard<std::mutex> lock(database_.mutex());

    const char* sql =
        "INSERT INTO build_reports ("
        "  id, submission_id, build_system, passed, details, analyzed_at,"
        "  overridden, override_comment, overridden_at"
        ") VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9) "
        "ON CONFLICT(submission_id) DO UPDATE SET "
        "  id = excluded.id,"
        "  build_system = excluded.build_system,"
        "  passed = excluded.passed,"
        "  details = excluded.details,"
        "  analyzed_at = excluded.analyzed_at,"
        "  overridden = excluded.overridden,"
        "  override_comment = excluded.override_comment,"
        "  overridden_at = excluded.overridden_at;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(database_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(
            std::string("Failed to prepare build_report upsert: ") +
            sqlite3_errmsg(database_.handle()));
    }
    StatementGuard guard(rawStmt);

    const std::string buildSysStr = report.buildSystem().toString();
    sqlite3_bind_text(rawStmt, 1, report.id().value().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(rawStmt, 2, report.submissionId().value().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(rawStmt, 3, buildSysStr.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(rawStmt, 4, report.passed() ? 1 : 0);
    sqlite3_bind_text(rawStmt, 5, report.details().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(rawStmt, 6, toEpochSeconds(report.analyzedAt().value()));
    sqlite3_bind_int(rawStmt, 7, report.isOverridden() ? 1 : 0);

    if (report.overrideComment().has_value()) {
        sqlite3_bind_text(
            rawStmt, 8, report.overrideComment()->c_str(), -1, SQLITE_TRANSIENT);
    } else {
        sqlite3_bind_null(rawStmt, 8);
    }

    if (report.overriddenAt().has_value()) {
        sqlite3_bind_int64(rawStmt, 9, toEpochSeconds(report.overriddenAt()->value()));
    } else {
        sqlite3_bind_null(rawStmt, 9);
    }

    if (sqlite3_step(rawStmt) != SQLITE_DONE) {
        throw std::runtime_error(
            std::string("Failed to save build_report: ") +
            sqlite3_errmsg(database_.handle()));
    }
}

std::optional<BuildReport> SqliteBuildReportRepository::findBySubmissionId(
    const SubmissionId& submissionId) const {
    std::lock_guard<std::mutex> lock(database_.mutex());

    const char* sql =
        "SELECT id, submission_id, build_system, passed, details, analyzed_at,"
        "       overridden, override_comment, overridden_at "
        "FROM build_reports WHERE submission_id = ?1 LIMIT 1;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(database_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(
            std::string("Failed to prepare findBySubmissionId: ") +
            sqlite3_errmsg(database_.handle()));
    }
    StatementGuard guard(rawStmt);

    sqlite3_bind_text(rawStmt, 1, submissionId.value().c_str(), -1, SQLITE_TRANSIENT);

    const int rc = sqlite3_step(rawStmt);
    if (rc == SQLITE_ROW) {
        return mapRow(rawStmt);
    }
    if (rc == SQLITE_DONE) {
        return std::nullopt;
    }

    throw std::runtime_error(
        std::string("Failed to query build_report: ") + sqlite3_errmsg(database_.handle()));
}

std::vector<BuildReport> SqliteBuildReportRepository::findAll() const {
    std::lock_guard<std::mutex> lock(database_.mutex());

    const char* sql =
        "SELECT id, submission_id, build_system, passed, details, analyzed_at,"
        "       overridden, override_comment, overridden_at "
        "FROM build_reports ORDER BY analyzed_at DESC;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(database_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(
            std::string("Failed to prepare findAll build_reports: ") +
            sqlite3_errmsg(database_.handle()));
    }
    StatementGuard guard(rawStmt);

    std::vector<BuildReport> results;
    while (true) {
        const int rc = sqlite3_step(rawStmt);
        if (rc == SQLITE_ROW) {
            results.push_back(mapRow(rawStmt));
        } else if (rc == SQLITE_DONE) {
            break;
        } else {
            throw std::runtime_error(
                std::string("Failed iterating build_reports: ") +
                sqlite3_errmsg(database_.handle()));
        }
    }
    return results;
}