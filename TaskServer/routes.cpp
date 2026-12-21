//
//
#include "routes.h"
#include <drogon/drogon.h>
#include <functional>
#include "sqlite_storage.h"
void registerHelloRoute() {
    drogon::app().registerHandler(
     "/",
     [](const drogon::HttpRequestPtr& request, std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
         auto response = drogon::HttpResponse::newHttpResponse();
         auto name = request->getParameter("name");
         response->setBody("Hello " + name + " from drogon!");
         callback(response);
     },
     {drogon::Get}
 );
}

void registerDbTasksRoute() {
    drogon::app().registerHandler(
        "/tasks",
        [](const drogon::HttpRequestPtr&,
            std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            Json::Value databaseTasks(Json::arrayValue);
            auto response = drogon::HttpResponse::newHttpResponse();
            if (!loadDatabaseTasks(databaseTasks)) {
                response->setStatusCode(drogon::k500InternalServerError);
                response->setBody("Cannot load database");
            }else {
                response = drogon::HttpResponse::newHttpJsonResponse(databaseTasks);
            }
            callback(response);
        },
        {drogon::Get}
    );
}



void registerCreateDbTaskRoute() {
    drogon::app().registerHandler(
        "/tasks",
        [](const drogon::HttpRequestPtr& request,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            auto response = drogon::HttpResponse::newHttpResponse();
            auto json = request->getJsonObject();
            if (!json || !json->isObject() || !(*json)["title"].isString()) {
            response->setStatusCode(drogon::k400BadRequest);
            response->setBody("JSON must contain a string title");
        } else {
            auto title = (*json)["title"].asString();
            if (title.empty()) {
                response->setStatusCode(drogon::k400BadRequest);
                response->setBody("Title is empty");
                callback(response);
                return;
            }
            int newId = insertDatabaseTask(title);
            bool saved = newId > 0;
            Json::Value task;
            if (saved) {
                task["title"] = title;
                task["id"] = newId;
                task["completed"] = false;
                response = drogon::HttpResponse::newHttpJsonResponse(task);
                response->setStatusCode(drogon::k201Created);
            }
            else {
                response->setStatusCode(drogon::k500InternalServerError);
                response->setBody("Save failed");
            }
        }
            callback(response);
        },
        {drogon::Post}
    );
}

void registerCompleteDbTaskRoute() {
    drogon::app().registerHandler(
        "/tasks/{id}/complete",
        [](const drogon::HttpRequestPtr&,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback,
           int id) {
            auto response = drogon::HttpResponse::newHttpResponse();
            int result = completeDatabaseTask(id);
            switch (result) {
                case -1:
                    response->setStatusCode(drogon::k500InternalServerError);
                    response->setBody("Save failed");
                    break;
                case 0:
                    response->setStatusCode(drogon::k404NotFound);
                    response->setBody("Task not found");
                    break;
               case 1:
                    response->setBody("Success");
                    break;
            }
            callback(response);
        },
        {drogon::Post}
    );
}

void registerDeleteDbTaskRoute() {
    drogon::app().registerHandler(
        "/tasks/{id}",
        [](const drogon::HttpRequestPtr&,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback,
           int id) {
            auto response = drogon::HttpResponse::newHttpResponse();
            int result = deleteDatabaseTask(id);
            switch (result) {
                case -1:
                    response->setStatusCode(drogon::k500InternalServerError);
                    response->setBody("Save failed");
                    break;
                case 0:
                    response->setStatusCode(drogon::k404NotFound);
                    response->setBody("Task not found");
                    break;
               case 1:
                    response->setBody("Success");
                    break;
            }
            callback(response);
        },
        {drogon::Delete}
    );
}

void registerGetDbTaskRoute() {
    drogon::app().registerHandler(
        "/tasks/{id}",
        [](const drogon::HttpRequestPtr&,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback,
           int id) {
            Json::Value task;
            auto response = drogon::HttpResponse::newHttpResponse();
            int result = getDatabaseTask(id, task);
            switch (result) {
                case -1:
                    response->setStatusCode(drogon::k500InternalServerError);
                    response->setBody("Database query failed");
                    break;
                case 0:
                    response->setStatusCode(drogon::k404NotFound);
                    response->setBody("Task not found");
                    break;
                case 1:
                    response = drogon::HttpResponse::newHttpJsonResponse(task);
                    break;
            }
            callback(response);
        },
        {drogon::Get}
    );
}

void registerUpdateDbTaskTitleRoute() {
    drogon::app().registerHandler(
        "/tasks/{id}",
        [](const drogon::HttpRequestPtr& request,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback,
           int id) {
            auto response = drogon::HttpResponse::newHttpResponse();
            auto json = request->getJsonObject();
            std::string title;
           if (!json || !json->isObject() || !(*json)["title"].isString()) {
               response->setStatusCode(drogon::k400BadRequest);
               response->setBody("JSON must contain a string title");
               callback(response);
               return;
           }
            title = (*json)["title"].asString();
            if (title.empty()) {
                response->setStatusCode(drogon::k400BadRequest);
                response->setBody("Title is empty");
                callback(response);
                return;
            }
            int result = updateDatabaseTaskTitle(id, title);
            switch (result) {
                case -1:
                    response->setStatusCode(drogon::k500InternalServerError);
                    response->setBody("failed");
                    break;
                case 0:
                    response->setStatusCode(drogon::k404NotFound);
                    response->setBody("Task not found");
                    break;
               case 1:
                    response->setBody("Success");
                    break;
            }
            callback(response);
        },
        {drogon::Patch}
    );
}