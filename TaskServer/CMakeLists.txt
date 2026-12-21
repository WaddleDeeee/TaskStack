add_executable(TaskServer main.cpp routes.cpp sqlite_storage.cpp)
target_link_libraries(TaskServer PRIVATE Drogon::Drogon SQLite::SQLite3)
