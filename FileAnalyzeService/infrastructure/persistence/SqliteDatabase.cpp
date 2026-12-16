#include "SqliteDatabase.hpp"

#include <stdexcept>
#include <string>

SqliteDatabase::SqliteDatabase(const std::filesystem::path& dbPath) {
    if (dbPath.has_parent_path()) {
        std::filesystem::create_directories(dbPath.parent_path());
    }

    const int flags = SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX;
    if (sqlite3_open_v2(dbPath.string().c_str(), &db_, flags, nullptr) != SQLITE_OK) {
        const std::string err = db_ ? sqlite3_errmsg(db_) : "unknown sqlite open error";
        if (db_) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
        throw std::runtime_error("Failed to open SQLite database: " + err);
    }

    sqlite3_busy_timeout(db_, 5000);
    execute("PRAGMA journal_mode = WAL;");
    execute("PRAGMA synchronous = NORMAL;");
    execute("PRAGMA foreign_keys = ON;");
}

SqliteDatabase::~SqliteDatabase() {
    if (db_ != nullptr) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

void SqliteDatabase::execute(std::string_view sql) {
    char* errMsg = nullptr;
    const std::string sqlStr(sql);
    if (sqlite3_exec(db_, sqlStr.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        const std::string error = errMsg ? errMsg : "unknown sqlite exec error";
        sqlite3_free(errMsg);
        throw std::runtime_error("SQLite error: " + error);
    }
}