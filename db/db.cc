#include "db.h"

static sqlite3 *g_db = nullptr;

int db_open(const char *path)
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS users ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " username TEXT UNIQUE NOT NULL,"
        " email TEXT UNIQUE NOT NULL,"
        " password_hash TEXT NOT NULL);"

        "CREATE TABLE IF NOT EXISTS exercises ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " name TEXT UNIQUE NOT NULL,"
        " muscle_group TEXT NOT NULL,"
        " description TEXT NOT NULL);"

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
        " weight_kg REAL NOT NULL);"

        "INSERT OR IGNORE INTO exercises (name, muscle_group, description) VALUES"
        " ('Bench Press', 'Chest', 'Lie on a bench and press the bar upward.'),"
        " ('Squat', 'Legs', 'Lower your hips with the bar on your back, then stand.'),"
        " ('Deadlift', 'Back', 'Lift the bar from the floor to hip height.'),"
        " ('Overhead Press', 'Shoulders', 'Press the bar from shoulders to overhead.'),"
        " ('Pull-up', 'Back', 'Pull your chin above a fixed bar.'),"
        " ('Barbell Row', 'Back', 'Row the bar to your lower chest while hinged.'),"
        " ('Bicep Curl', 'Arms', 'Curl the weight up by bending the elbow.'),"
        " ('Plank', 'Core', 'Hold a straight line on forearms and toes.');";

    if (sqlite3_open(path, &g_db) != SQLITE_OK)
        return -1;
    sqlite3_exec(g_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    if (sqlite3_exec(g_db, sql, nullptr, nullptr, nullptr) != SQLITE_OK)
        return -1;
    return 0;
}

sqlite3 *db_handle(void)
{
    return g_db;
}
