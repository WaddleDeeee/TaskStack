#ifndef TASKSERVER_JSON_STORAGE_H
#define TASKSERVER_JSON_STORAGE_H

#include <json/json.h>

bool saveTasks(const Json::Value& tasks);
bool loadJsonTasks(Json::Value& tasks, int& nextTaskId);

#endif //TASKSERVER_JSON_STORAGE_H
