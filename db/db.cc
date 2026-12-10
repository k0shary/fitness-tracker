#include "db.h"
#include "exercises.h"

static sqlite3 *g_db = nullptr;

static const char *ALL_SCHEMA =
    "CREATE TABLE IF NOT EXISTS users ("
    " id INTEGER PRIMARY KEY AUTOINCREMENT,"
    " username TEXT UNIQUE NOT NULL,"
    " email TEXT UNIQUE NOT NULL,"
    " password_hash TEXT NOT NULL);"

    EXERCISES_SCHEMA

    "CREATE TABLE IF NOT EXISTS workouts ("
    " id INTEGER PRIMARY KEY AUTOINCREMENT,"
    " user_id INTEGER NOT NULL REFERENCES users(id),"
    " workout_date TEXT NOT NULL,"
    " notes TEXT);"

    "CREATE TABLE IF NOT EXISTS workout_sets ("
    " id INTEGER PRIMARY KEY AUTOINCREMENT,"
    " workout_id INTEGER NOT NULL REFERENCES workouts(id) ON DELETE CASCADE,"
    " exercise_id INTEGER NOT NULL REFERENCES exercises(id),"
    " reps INTEGER NOT NULL,"
    " weight_kg REAL NOT NULL);";

int db_open_schema(const char *path, const char *schema)
{
    if (sqlite3_open(path, &g_db) != SQLITE_OK)
        return -1;
    sqlite3_exec(g_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    if (sqlite3_exec(g_db, schema, nullptr, nullptr, nullptr) != SQLITE_OK)
        return -1;
    return 0;
}

int db_open(const char *path)
{
    return db_open_schema(path, ALL_SCHEMA);
}

sqlite3 *db_handle(void)
{
    return g_db;
}
