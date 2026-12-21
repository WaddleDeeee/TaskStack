#include "sqlite_storage.h"
#include <iostream>
#include <sqlite3.h>

constexpr const char* kDatabasePath =
    "tasks.db";

bool loadDatabaseTasks(Json::Value& databaseTasks) {
    sqlite3* db = nullptr;
    if (sqlite3_open(kDatabasePath, &db) != SQLITE_OK) {
        std::cerr << "Cannot open tasks.db\n";
        sqlite3_close(db);
        return false;
    }

    sqlite3_stmt* statement = nullptr;
    int result = sqlite3_prepare_v2(
        db, "SELECT id, title, completed FROM tasks", -1, &statement, nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return false;
    }

    while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
        Json::Value task(Json::objectValue);
        task["id"] = sqlite3_column_int(statement, 0);
        task["title"] = reinterpret_cast<const char*>(sqlite3_column_text(statement, 1));
        task["completed"] = sqlite3_column_int(statement, 2) != 0;
        databaseTasks.append(task);
    }

    bool success = result == SQLITE_DONE;
    if (!success) {
        std::cerr << sqlite3_errmsg(db) << '\n';
    }

    sqlite3_finalize(statement);
    sqlite3_close(db);
    return success;
}

int insertDatabaseTask(const std::string& title) {
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;

    if (sqlite3_open(kDatabasePath, &db) != SQLITE_OK) {
        std::cerr << "Cannot open tasks.db\n";
        sqlite3_close(db);
        return -1;
    }
    int result = sqlite3_prepare_v2(
        db, "INSERT INTO tasks (title) VALUES (?)", -1, &statement, nullptr
    );
    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }

    int bindResult = sqlite3_bind_text(
    statement, 1, title.c_str(), -1, SQLITE_TRANSIENT
);
    if (bindResult != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }
    result = sqlite3_step(statement);
    bool success = result == SQLITE_DONE;
    if (!success) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }else {
        int newId = static_cast<int>(sqlite3_last_insert_rowid(db));
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return newId;
    }
}

int completeDatabaseTask(int id) {
    // 1: the task was found and updated.
    // 0: the SQL statement succeeded but found no matching ID.
    // -1: the database operation failed.
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;

    if (sqlite3_open(kDatabasePath, &db) != SQLITE_OK) {
        std::cerr << "Cannot open tasks.db\n";
        sqlite3_close(db);
        return -1;
    }

    int result = sqlite3_prepare_v2(
        db, "UPDATE tasks SET completed = 1 WHERE id = ?", -1, &statement, nullptr
    );
    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }

    int bindResult = sqlite3_bind_int(statement, 1, id);
    if (bindResult != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }
    result = sqlite3_step(statement);
    bool success = result == SQLITE_DONE;
    if (!success) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }else {
        int changed = sqlite3_changes(db);
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return changed;
    }

}

int deleteDatabaseTask(int id) {
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;

    if (sqlite3_open(kDatabasePath, &db) != SQLITE_OK) {
        std::cerr << "Cannot open tasks.db\n";
        sqlite3_close(db);
        return -1;
    }

    int result = sqlite3_prepare_v2(
        db, "DELETE FROM tasks WHERE id = ?", -1, &statement, nullptr
    );
    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }

    int bindResult = sqlite3_bind_int(statement, 1, id);
    if (bindResult != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }
    result = sqlite3_step(statement);
    bool success = result == SQLITE_DONE;
    if (!success) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }else {
        int changed = sqlite3_changes(db);
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return changed;
    }

}

int getDatabaseTask(int id, Json::Value& task) {
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;

    if (sqlite3_open(kDatabasePath,&db) != SQLITE_OK) {
        std::cerr << "Cannot open tasks.db\n";
        sqlite3_close(db);
        return -1;
    }
    int result = sqlite3_prepare_v2(
        db, "SELECT id, title, completed FROM tasks WHERE id = ?", -1, &statement, nullptr
    );

    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }

    int bindResult = sqlite3_bind_int(statement, 1, id);
    if (bindResult != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }
    result = sqlite3_step(statement);
    int status;

    if (result == SQLITE_ROW) {
        task["id"] = sqlite3_column_int(statement, 0);
        task["title"] = reinterpret_cast<const char*>(sqlite3_column_text(statement, 1));
        task["completed"] = sqlite3_column_int(statement, 2) != 0;
        status = 1;
    } else if (result == SQLITE_DONE) {
        status = 0;
    } else {
        std::cerr << sqlite3_errmsg(db) << '\n';
        status = -1;
    }

    sqlite3_finalize(statement);
    sqlite3_close(db);
    return status;
}

int updateDatabaseTaskTitle(int id, const std::string& title) {
    sqlite3* db = nullptr;
    sqlite3_stmt* statement = nullptr;

    if (sqlite3_open(kDatabasePath, &db) != SQLITE_OK) {
        std::cerr << "Cannot open tasks.db\n";
        sqlite3_close(db);
        return -1;
    }
    int result = sqlite3_prepare_v2(
        db, "UPDATE tasks SET title = ? WHERE id = ?", -1, &statement, nullptr
    );
    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }

    int bindResult1 = sqlite3_bind_text(
    statement, 1, title.c_str(), -1, SQLITE_TRANSIENT
);
    if (bindResult1 != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }

    int bindResult2 = sqlite3_bind_int(statement, 2, id);
    if (bindResult2 != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }

    result = sqlite3_step(statement);
    bool success = result == SQLITE_DONE;
    if (!success) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return -1;
    }else {
        int changed = sqlite3_changes(db);
        sqlite3_finalize(statement);
        sqlite3_close(db);
        return changed;
    }
}

bool initializeDatabase() {
    sqlite3* db = nullptr;

    if (sqlite3_open(kDatabasePath, &db) != SQLITE_OK) {
        std::cerr << "Cannot open tasks.db\n";
        sqlite3_close(db);
        return false;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS tasks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "title TEXT NOT NULL,"
        "completed INTEGER NOT NULL DEFAULT 0"
        ");";

    int result = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
    if (result != SQLITE_OK) {
        std::cerr << sqlite3_errmsg(db) << '\n';
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}