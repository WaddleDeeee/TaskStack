#include <iostream>
#include <drogon/drogon.h>
#include <functional>
#include <utility>
#include <chrono>
#include <mutex>
bool allowRequest() {
    static std::mutex limiterMutex;
    static auto windowStart = std::chrono::steady_clock::now();
    static int requestCount = 0;
    bool allowed;
    {
        std::lock_guard<std::mutex> lock(limiterMutex);
        auto now = std::chrono::steady_clock::now();
        if (now - windowStart > std::chrono::seconds(10)) {
            windowStart = now;
            requestCount = 0;
        }
        if (requestCount < 3) {
            requestCount++;
            allowed = true;
        }else
            allowed = false;
    }
    return allowed;
}

void handleTaskRequest(
    const drogon::HttpRequestPtr& request,
    std::function<void(const drogon::HttpResponsePtr&)>&& callback
) {
    if (!allowRequest()) {
        auto response = drogon::HttpResponse::newHttpResponse();
        response->setStatusCode(drogon::k429TooManyRequests);
        response->setBody("too many requests");
        callback(response);
        return;
    }
    drogon::app().forward(
         request,
         std::move(callback),
"http://127.0.0.1:8848"
 );
}
int main() {

    drogon::app().registerHandler(
        "/health",
        [](const drogon::HttpRequestPtr&,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
            auto response = drogon::HttpResponse::newHttpResponse();
            response->setBody("gateway ok");
            callback(response);
        },
        {drogon::Get}
    );

    drogon::app().registerHandler(
       "/tasks",
       [](const drogon::HttpRequestPtr& request,
          std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
           handleTaskRequest(request, std::move(callback));
       },
       {drogon::Get ,drogon::Post}
   );
    drogon::app().registerHandler(
        "/tasks/{id}",
        [](const drogon::HttpRequestPtr& request,
           std::function<void(const drogon::HttpResponsePtr&)>&& callback,int id) {
            handleTaskRequest(request, std::move(callback));
        },
        {drogon::Get,drogon::Patch}
    );
    drogon::app().registerHandler(
     "/tasks/{id}/complete",
     [](const drogon::HttpRequestPtr& request,
        std::function<void(const drogon::HttpResponsePtr&)>&& callback,int id) {
         handleTaskRequest(request, std::move(callback));
     },
     {drogon::Post}
 );


    drogon::app().addListener("127.0.0.1", 8080).run();
    return 0;
}
