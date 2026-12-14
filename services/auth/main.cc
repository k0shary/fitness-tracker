#include <drogon/drogon.h>
#include <sodium.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../db/db.h"
#include "../../db/users.h"

int main(void)
{
    const char *path = getenv("DB_PATH");
    if (path == nullptr)
        path = "auth.db";

    if (sodium_init() < 0)
        return 1;
    if (db_open_schema(path, USERS_SCHEMA) != 0) {
        fprintf(stderr, "cannot open database %s\n", path);
        return 1;
    }
    drogon::app()
        .setThreadNum(1)
        .addListener("0.0.0.0", 8082)
        .run();
    return 0;
}
