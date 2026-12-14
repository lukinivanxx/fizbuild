#include "SqliteSubmissionRepository.hpp"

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

Submission rowToSubmission(sqlite3_stmt* stmt) {
    const char* idText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
    const char* assignmentIdText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
    const char* studentIdText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
    const char* fileRefText = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
    int64_t submittedAtMs = sqlite3_column_int64(stmt, 4);
    bool isOnTime = sqlite3_column_int(stmt, 5) != 0;

    SubmittedAt::TimePoint tp{std::chrono::milliseconds(submittedAtMs)};

    return rehydrateSubmission(
        SubmissionId(idText ? idText : ""),
        AssignmentId(assignmentIdText ? assignmentIdText : ""),
        StudentId(studentIdText ? studentIdText : ""),
        FileReference(fileRefText ? fileRefText : ""),
        SubmittedAt(tp),
        isOnTime);
}
} // namespace

SqliteSubmissionRepository::SqliteSubmissionRepository(SqliteDatabase& database)
    : db_(database) {}

void SqliteSubmissionRepository::save(const Submission& submission) {
    std::lock_guard lock(db_.mutex());

    const char* sql = R"SQL(
        INSERT INTO submissions (id, assignment_id, student_id, file_reference, submitted_at_ms, is_on_time)
        VALUES (?, ?, ?, ?, ?, ?)
        ON CONFLICT(id) DO UPDATE SET
            assignment_id = excluded.assignment_id,
            student_id = excluded.student_id,
            file_reference = excluded.file_reference,
            submitted_at_ms = excluded.submitted_at_ms,
            is_on_time = excluded.is_on_time;
    )SQL";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    int64_t submittedAtMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                                submission.submittedAt().value().time_since_epoch())
                                .count();

    sqlite3_bind_text(stmt.get(), 1, submission.id().value().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt.get(), 2, submission.assignmentId().value().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt.get(), 3, submission.studentId().value().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt.get(), 4, submission.fileReference().value().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt.get(), 5, submittedAtMs);
    sqlite3_bind_int(stmt.get(), 6, submission.isOnTime() ? 1 : 0);

    if (sqlite3_step(stmt.get()) != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
}

std::optional<Submission> SqliteSubmissionRepository::findById(
    const SubmissionId& id) const {
    std::lock_guard lock(db_.mutex());

    const char* sql =
        "SELECT id, assignment_id, student_id, file_reference, submitted_at_ms, is_on_time "
        "FROM submissions WHERE id = ?;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    sqlite3_bind_text(stmt.get(), 1, id.value().c_str(), -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmt.get());
    if (rc == SQLITE_ROW) {
        return rowToSubmission(stmt.get());
    }
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    return std::nullopt;
}

std::vector<Submission> SqliteSubmissionRepository::findByAssignmentId(
    const AssignmentId& assignmentId) const {
    std::lock_guard lock(db_.mutex());

    const char* sql =
        "SELECT id, assignment_id, student_id, file_reference, submitted_at_ms, is_on_time "
        "FROM submissions WHERE assignment_id = ?;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    sqlite3_bind_text(stmt.get(), 1, assignmentId.value().c_str(), -1, SQLITE_TRANSIENT);

    std::vector<Submission> result;
    int rc = SQLITE_OK;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        result.push_back(rowToSubmission(stmt.get()));
    }
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    return result;
}

std::vector<Submission> SqliteSubmissionRepository::findByStudentId(
    const StudentId& studentId) const {
    std::lock_guard lock(db_.mutex());

    const char* sql =
        "SELECT id, assignment_id, student_id, file_reference, submitted_at_ms, is_on_time "
        "FROM submissions WHERE student_id = ?;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    sqlite3_bind_text(stmt.get(), 1, studentId.value().c_str(), -1, SQLITE_TRANSIENT);

    std::vector<Submission> result;
    int rc = SQLITE_OK;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        result.push_back(rowToSubmission(stmt.get()));
    }
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    return result;
}

std::vector<Submission> SqliteSubmissionRepository::findAll() const {
    std::lock_guard lock(db_.mutex());

    const char* sql =
        "SELECT id, assignment_id, student_id, file_reference, submitted_at_ms, is_on_time "
        "FROM submissions;";

    sqlite3_stmt* rawStmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &rawStmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    StmtGuard stmt(rawStmt);

    std::vector<Submission> result;
    int rc = SQLITE_OK;
    while ((rc = sqlite3_step(stmt.get())) == SQLITE_ROW) {
        result.push_back(rowToSubmission(stmt.get()));
    }
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(sqlite3_errmsg(db_.handle()));
    }
    return result;
}