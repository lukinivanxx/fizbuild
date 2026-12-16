#pragma once

#include <filesystem>
#include <mutex>
#include <sqlite3.h>
#include <string_view>

class SqliteDatabase {
public:
    explicit SqliteDatabase(const std::filesystem::path& dbPath);
    ~SqliteDatabase();

    SqliteDatabase(const SqliteDatabase&) = delete;
    SqliteDatabase& operator=(const SqliteDatabase&) = delete;

    sqlite3* handle() const noexcept { return db_; }
    std::mutex& mutex() const noexcept { return mutex_; }

    void execute(std::string_view sql);

private:
    sqlite3* db_ = nullptr;
    mutable std::mutex mutex_;
};