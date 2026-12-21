#include <drogon/drogon.h>
#include <string>
#include "routes.h"
#include "sqlite_storage.h"

int main(int argc, char *argv[]) {

    if (!initializeDatabase()) {
        return 1;
    }

    registerHelloRoute();

    registerDbTasksRoute();

    registerCreateDbTaskRoute();

    registerCompleteDbTaskRoute();

    registerDeleteDbTaskRoute();

    registerGetDbTaskRoute();

    registerUpdateDbTaskTitleRoute();
    drogon::app().addListener("127.0.0.1",8848).run();
    return 0;
}