#include "SqliteDatabase.hpp"

#include <stdexcept>

SqliteDatabase::SqliteDatabase(const std::string& dbPath) {
    if (sqlite3_open(dbPath.c_str(), &db_) != SQLITE_OK) {
        std::string err = db_ ? sqlite3_errmsg(db_) : "Unknown SQLite open error";
        if (db_) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
        throw std::runtime_error("Failed to open SQLite database: " + err);
    }

    initializeSchema();
}

SqliteDatabase::~SqliteDatabase() {
    if (db_) {
        sqlite3_close(db_);
    }
}

sqlite3* SqliteDatabase::handle() const noexcept {
    return db_;
}

std::mutex& SqliteDatabase::mutex() const noexcept {
    return mutex_;
}

void SqliteDatabase::initializeSchema() {
    const char* sql = R"SQL(
        PRAGMA foreign_keys = ON;
        PRAGMA journal_mode = WAL;

        CREATE TABLE IF NOT EXISTS assignments (
            id TEXT PRIMARY KEY,
            name TEXT NOT NULL,
            due_date_ms INTEGER NOT NULL,
            build_system TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS submissions (
            id TEXT PRIMARY KEY,
            assignment_id TEXT NOT NULL,
            student_id TEXT NOT NULL,
            file_reference TEXT NOT NULL,
            submitted_at_ms INTEGER NOT NULL,
            is_on_time INTEGER NOT NULL,
            FOREIGN KEY (assignment_id) REFERENCES assignments(id)
        );

        CREATE INDEX IF NOT EXISTS idx_submissions_assignment ON submissions(assignment_id);
        CREATE INDEX IF NOT EXISTS idx_submissions_student ON submissions(student_id);
    )SQL";

    char* errMsg = nullptr;
    if (sqlite3_exec(db_, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::string err = errMsg ? errMsg : "Unknown schema error";
        sqlite3_free(errMsg);
        throw std::runtime_error("Failed to initialize SQLite schema: " + err);
    }
}