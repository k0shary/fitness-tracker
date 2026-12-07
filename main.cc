#include <drogon/drogon.h>
#include <sodium.h>
#include <stdio.h>
#include <stdlib.h>
#include "db/db.h"

int main(void)
{
    const char *path = getenv("DB_PATH");
    if (path == NULL)
        path = "fitness.db";

    if (sodium_init() < 0)
        return 1;
    if (db_open(path) != 0) {
        fprintf(stderr, "cannot open database %s\n", path);
        return 1;
    }

    drogon::app()
        .setThreadNum(1)
        .addListener("0.0.0.0", 8080)
        .setDocumentRoot(UI_DIR)
        .enableSession(7200)
        // .setHomePage("index.html")
        .run();

    return 0;
}
