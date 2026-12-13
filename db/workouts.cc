#include "workouts.h"
#include "db.h"
#include <sqlite3.h>
#include <string.h>
#include <stdio.h>

//find existing workouts for a specific user and date
//if none exists create one
static int find_or_create_workout(int user_id, const char *date)
{
    sqlite3_stmt *st;
    int id = -1;

    if (sqlite3_prepare_v2(db_handle(),
            "SELECT id FROM workouts WHERE user_id = ? AND workout_date = ?",
            -1, &st, nullptr) != SQLITE_OK)
        return -1;
    sqlite3_bind_int(st, 1, user_id);
    sqlite3_bind_text(st, 2, date, -1, SQLITE_STATIC);
    if (sqlite3_step(st) == SQLITE_ROW)
        id = sqlite3_column_int(st, 0);
    sqlite3_finalize(st);
    if (id != -1)
        return id;

    if (sqlite3_prepare_v2(db_handle(),
            "INSERT INTO workouts (user_id, workout_date) VALUES (?, ?)",
            -1, &st, nullptr) != SQLITE_OK)
        return -1;
    sqlite3_bind_int(st, 1, user_id);
    sqlite3_bind_text(st, 2, date, -1, SQLITE_STATIC);
    if (sqlite3_step(st) == SQLITE_DONE)
        id = (int)sqlite3_last_insert_rowid(db_handle());
    sqlite3_finalize(st);
    return id;
}

int workout_add_set(int user_id, const char *date, int exercise_id, const char *exercise_name,
                    int reps, double weight)
{
    sqlite3_stmt *st;
    int rc;
    int workout_id = find_or_create_workout(user_id, date);

    if (workout_id < 0)
        return -1;
    if (sqlite3_prepare_v2(db_handle(),
            "INSERT INTO workout_sets (workout_id, exercise_id, exercise_name, reps, weight_kg) "
            "VALUES (?, ?, ?, ?, ?)", -1, &st, nullptr) != SQLITE_OK)
        return -1;
    sqlite3_bind_int(st, 1, workout_id);
    sqlite3_bind_int(st, 2, exercise_id);
    sqlite3_bind_text(st, 3, exercise_name, -1, SQLITE_STATIC);
    sqlite3_bind_int(st, 4, reps);
    sqlite3_bind_double(st, 5, weight);
    rc = sqlite3_step(st);
    sqlite3_finalize(st);
    return (rc == SQLITE_DONE) ? 0 : -1;
}

int workout_list(int user_id, WorkoutRow *out, int max)
{
    sqlite3_stmt *st;
    int n = 0;

    if (sqlite3_prepare_v2(db_handle(),
            "SELECT COUNT(*), w.workout_date, s.exercise_id, s.exercise_name, "
            "       s.reps, s.weight_kg "
            "FROM workout_sets s "
            "JOIN workouts w ON w.id = s.workout_id "
            "WHERE w.user_id = ? "
            "GROUP BY w.workout_date, s.exercise_id, s.reps, s.weight_kg "
            "ORDER BY w.workout_date DESC, MAX(s.id) DESC",
            -1, &st, nullptr) != SQLITE_OK) {
        fprintf(stderr, "workout_list: %s\n", sqlite3_errmsg(db_handle()));
        return 0;
    }
    sqlite3_bind_int(st, 1, user_id);
    while (n < max && sqlite3_step(st) == SQLITE_ROW) {
        out[n].sets = sqlite3_column_int(st, 0);
        strncpy(out[n].date, (const char *)sqlite3_column_text(st, 1), sizeof(out[n].date) - 1);
        out[n].date[sizeof(out[n].date) - 1] = '\0';
        out[n].exercise_id = sqlite3_column_int(st, 2);
        strncpy(out[n].exercise, (const char *)sqlite3_column_text(st, 3), sizeof(out[n].exercise) - 1);
        out[n].exercise[sizeof(out[n].exercise) - 1] = '\0';
        out[n].reps = sqlite3_column_int(st, 4);
        out[n].weight = sqlite3_column_double(st, 5);
        n++;
    }
    sqlite3_finalize(st);
    return n;
}

int workout_delete_group(int user_id, const char *date, int exercise_id,
                         int reps, double weight)
{
    sqlite3_stmt *st;
    int rc;

    if (sqlite3_prepare_v2(db_handle(),
            "DELETE FROM workout_sets WHERE exercise_id = ? AND reps = ? "
            "AND weight_kg = ? AND workout_id IN "
            "(SELECT id FROM workouts WHERE user_id = ? AND workout_date = ?)",
            -1, &st, nullptr) != SQLITE_OK)
        return -1;
    sqlite3_bind_int(st, 1, exercise_id);
    sqlite3_bind_int(st, 2, reps);
    sqlite3_bind_double(st, 3, weight);
    sqlite3_bind_int(st, 4, user_id);
    sqlite3_bind_text(st, 5, date, -1, SQLITE_STATIC);
    rc = sqlite3_step(st);
    sqlite3_finalize(st);
    return (rc == SQLITE_DONE) ? 0 : -1;
}
