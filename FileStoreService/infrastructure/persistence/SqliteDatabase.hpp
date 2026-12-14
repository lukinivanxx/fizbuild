#pragma once

#include <mutex>
#include <sqlite3.h>
#include <string>

class SqliteDatabase {
public:
    explicit SqliteDatabase(const std::string& dbPath);
    ~SqliteDatabase();

    SqliteDatabase(const SqliteDatabase&) = delete;
    SqliteDatabase& operator=(const SqliteDatabase&) = delete;

    sqlite3* handle() const noexcept;
    std::mutex& mutex() const noexcept;

private:
    void initializeSchema();

    sqlite3* db_ = nullptr;
    mutable std::mutex mutex_;
};