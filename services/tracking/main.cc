#include <drogon/drogon.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../db/db.h"
#include "../../db/workouts.h"

int main(void)
{
    const char *path = getenv("DB_PATH");
    if (path == nullptr)
        path = "tracking.db";

    if (db_open_schema(path, TRACKING_SCHEMA) != 0) {
        fprintf(stderr, "cannot open database %s\n", path);
        return 1;
    }
    drogon::app()
        .setThreadNum(1)
        .addListener("0.0.0.0", 8083)
        .run();
    return 0;
}
