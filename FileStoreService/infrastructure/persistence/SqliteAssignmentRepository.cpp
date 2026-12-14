#include "SqliteAssignmentRepository.hpp"

#include <chrono>
#include <stdexcept>
#include <string>

namespace {
class StmtGuard {
public:
    explicit StmtGuard(sqlite3_stmt* stmt) : stmt_(stmt) {}
    ~StmtGuard() {
        if (stmt_) sqlite3_finalize(stmt_);
    }
    sqlite3_stmt* get() const noexcept { return stmt_; }

private:
    sqlite3_stmt* stmt_;
};

Assignment rowToAssignment(sqlite3_stmt* stmt) {
    const char* idText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
    const char* nameText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
    int64_t dueDateMs = sqlite3_column_int64(stmt, 2);
    const char* buildSysText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

    DueDate::TimePoint tp{std::chrono::milliseconds(dueDateMs)};

    return rehydrateAssignment(
        AssignmentId(idText ? idText : ""),
        AssignmentName(nameText ? nameText : ""),
        DueDate(tp),
        BuildSystem::fromString(buildSysText ? buildSysText : ""));
}
} // namespace

SqliteAssignmentRepository::SqliteAssignmentRepository(SqliteDatabase& database)
    : db_(database) {}

void SqliteAssignmentRepository::save(const Assignment& assignment) {
    std::lock_guard lock(db_.mutex());

    const char* sql = R"SQL(
        INSERT INTO assignments (id, name, due_date_ms, build_system)
        VALUES (?, ?, ?, ?)
        ON CONFLICT(id) DO UPDATE SET
            name = excluded.name,
            due_date_ms = excluded.due_date_ms,
            build_system = excluded.build_system;
    )SQL";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    const std::string& id = assignment.id().value();
    const std::string& name = assignment.name().value();
    int64_t dueDateMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                            assignment.dueDate().value().time_since_epoch())
                            .count();
    std::string buildSys = assignment.buildSystem().toString();

    sqlite3_bind_text(stmt.get(), 1, id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt.get(), 2, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt.get(), 3, dueDateMs);
    sqlite3_bind_text(stmt.get(), 4, buildSys.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt.get()) != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
}

std::optional<Assignment> SqliteAssignmentRepository::findById(
    const AssignmentId& id) const {
    std::lock_guard lock(db_.mutex());

    const char* sql = "SELECT id, name, due_date_ms, build_system FROM assignments WHERE id = ?;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    sqlite3_bind_text(stmt.get(), 1, id.value().c_str(), -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmt.get());
    if (rc == SQLITE_ROW) {
        return rowToAssignment(stmt.get());
    }
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    return std::nullopt;
}

std::vector<Assignment> SqliteAssignmentRepository::findAll() const {
    std::lock_guard lock(db_.mutex());

    const char* sql = "SELECT id, name, due_date_ms, build_system FROM assignments;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    std::vector<Assignment> result;
    int rc = SQLITE_OK;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        result.push_back(rowToAssignment(stmt.get()));
    }
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    return result;
}