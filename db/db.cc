#include "db.h"

static sqlite3 *g_db = nullptr;

int db_open(const char *path)
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS users ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " username TEXT UNIQUE NOT NULL,"
        " email TEXT UNIQUE NOT NULL,"
        " password_hash TEXT NOT NULL);";

    if (sqlite3_open(path, &g_db) != SQLITE_OK)
        return -1;
    if (sqlite3_exec(g_db, sql, nullptr, nullptr, nullptr) != SQLITE_OK)
        return -1;
    return 0;
}

sqlite3 *db_handle(void)
{
    return g_db;
}
