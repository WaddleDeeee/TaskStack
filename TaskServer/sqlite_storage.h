#ifndef TASKSERVER_SQLITE_STORAGE_H
#define TASKSERVER_SQLITE_STORAGE_H


#include <sqlite3.h>
#include <json/json.h>
#include <string>

bool loadDatabaseTasks(Json::Value& databaseTasks);
int insertDatabaseTask(const std::string& title);
int completeDatabaseTask(int id);
int deleteDatabaseTask(int id);
int getDatabaseTask(int id, Json::Value& task);
int updateDatabaseTaskTitle(int id, const std::string& title);
bool initializeDatabase();

#endif //TASKSERVER_SQLITE_STORAGE_H
