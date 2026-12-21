//
//
#include "json_storage.h"
#include <fstream>
#include <iostream>
#include <string>

bool saveTasks(const Json::Value& tasks) {
    std::ofstream outfile("tasks.json");
    if (!outfile) {
        return false;
    }else {
        outfile << tasks;
        outfile.close();
        return !outfile.fail();
    }
}

bool loadJsonTasks(Json::Value& tasks, int& nextTaskId) {
    std::ifstream infile("tasks.json");
    if (!infile) {
        return true;  // Start with an empty task list when the file is absent.
    }

    Json::CharReaderBuilder builder;
    Json::Value loaded;
    std::string errors;

    if (!Json::parseFromStream(builder, infile, &loaded, &errors) || !loaded.isArray()) {
        std::cerr << "Cannot read tasks.json: " << errors << '\n';
        return false;
    }

    tasks = loaded;
    for (const auto& task : tasks) {
        int id = task["id"].asInt();
        if (id >= nextTaskId) {
            nextTaskId = id + 1;
        }
    }
    return true;
}