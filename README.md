# TaskStack

A C++17 task management API with a Drogon gateway, fixed-window rate limiting, and SQLite storage.

TaskStack is a local task management API written in C++17 with Drogon and SQLite. It runs as two processes. `TaskGateway` is the HTTP entry point and applies a request limit. `TaskServer` handles task operations and stores them in SQLite.

## Architecture

```mermaid
flowchart LR
    Client[HTTP client] -->|HTTP on localhost port 8080| Gateway[TaskGateway]
    Gateway -->|Local health response| Health[GET /health]
    Gateway -->|Task requests within the limit| Server[TaskServer on localhost port 8848]
    Gateway -->|Request limit reached| RateLimit[HTTP 429]
    Server -->|CRUD operations| SQLite[(SQLite tasks.db)]
```

| Component | Responsibility |
| --- | --- |
| `TaskGateway` | Serves its own health endpoint and forwards registered task routes to the backend. |
| `TaskServer` | Validates request bodies, looks up tasks, and handles create, read, update, completion, and delete operations. |
| SQLite | Persists task IDs, titles, and completion state in `tasks.db`. The backend creates the database and table on startup if needed. |

The gateway counts all forwarded task requests in a shared window of 10 seconds. It allows three requests per window and returns `429 Too Many Requests` when the quota is exhausted. A mutex protects the counter and `std::chrono::steady_clock` measures elapsed time. The health endpoint has its own handler and does not use the task quota. Both processes listen on IPv4 loopback.

## Build

Prerequisites are a C++17 compiler, CMake 3.16 or later, Drogon with its CMake package configuration, and SQLite development libraries. On macOS with Homebrew, install Drogon and CMake with `brew install drogon cmake`.

From the repository root on macOS:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
cmake --build build --parallel
```

If CMake already finds Drogon through its normal search paths, `cmake -S . -B build` is enough. On macOS installations where Drogon's `std::filesystem` check cannot find the C++ standard library headers, try configuring a fresh build directory with the active SDK's include path:

```sh
sdk="$(xcrun --show-sdk-path)"
CXXFLAGS="-isystem $sdk/usr/include/c++/v1" \
  cmake -S . -B build-sdk -DCMAKE_PREFIX_PATH="$(brew --prefix)"
cmake --build build-sdk --parallel
```

Use `build-sdk` in the commands below if you chose that build directory.

## Run locally

From the repository root, run the backend in one terminal:

```sh
./build/TaskServer/TaskServer
```

Run the gateway in a second terminal:

```sh
./build/TaskGateway/TaskGateway
```

The backend stores `tasks.db` in its current working directory. Start the backend from the same working directory on subsequent runs to use the same data. Start it from a clean writable directory when you need an empty database.

## HTTP endpoints

| Method | Path | Available on | Behavior |
| --- | --- | --- | --- |
| `GET` | `/health` | Gateway | Returns `gateway ok`. |
| `GET` | `/` | Backend | Returns a greeting. |
| `GET` | `/tasks` | Both | Returns the task list as JSON. |
| `POST` | `/tasks` | Both | Creates a task from a JSON body with a nonempty `title` string. Returns `201 Created` and the new task. |
| `GET` | `/tasks/{id}` | Both | Returns the task with the given ID. |
| `PATCH` | `/tasks/{id}` | Both | Changes the title using the same JSON field as task creation. |
| `POST` | `/tasks/{id}/complete` | Both | Marks the task as completed. |
| `DELETE` | `/tasks/{id}` | Backend | Deletes the task with the given ID. |

A task response has the fields `id`, `title`, and `completed`. The backend returns `400` for an invalid task title, `404` for a missing task ID, and `500` for a database error. The gateway forwards the backend response for requests it accepts.

### Quick example

```sh
curl -i http://127.0.0.1:8080/health
curl -i -X POST http://127.0.0.1:8080/tasks \
  -H 'Content-Type: application/json' \
  -d '{"title":"Review the task API"}'
curl -i http://127.0.0.1:8080/tasks
```

Use the `id` returned by task creation in the task-specific routes. If you hit the gateway limit during manual testing, wait for the current window to expire before sending another task request.

## Repository layout

```text
TaskStack/
├── CMakeLists.txt
├── README.md
├── TaskGateway/
│   ├── CMakeLists.txt
│   └── main.cpp
└── TaskServer/
    ├── CMakeLists.txt
    ├── main.cpp
    ├── routes.cpp and routes.h
    ├── sqlite_storage.cpp and sqlite_storage.h
    └── json_storage.cpp and json_storage.h
```

`routes.cpp` implements the HTTP handlers. `sqlite_storage.cpp` creates the database and uses prepared statements for task operations. `json_storage.*` preserves the earlier JSON file storage helper for reference. The current backend build uses SQLite.

## Verification

Both executables were built on macOS. A local integration check used a fresh database and verified the health endpoint, task creation and title updates through the gateway, completion, backend reads and deletion, and the gateway's `429` response after three task requests in one window.
