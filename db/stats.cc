#include "stats.h"
#include "db.h"
#include <cstdio>
#include <sqlite3.h>
#include <string.h>
#include <stdio.h>

///runs a query with one user_id parameter that returns a single int
static int query_int(const char *sql, int user_id)
{
    sqlite3_stmt *st;
    int value = 0;

    if (sqlite3_prepare_v2(db_handle(), sql, -1, &st, nullptr) != SQLITE_OK)
        return 0;
    sqlite3_bind_int(st, 1, user_id);
    if (sqlite3_step(st) == SQLITE_ROW)
        value = sqlite3_column_int(st, 0);
    sqlite3_finalize(st);
    return value;
}

int stats_get(int user_id, Stats *out)
{
    sqlite3_stmt *st;
    const unsigned char *d;

    out->total_sets = query_int(
        "SELECT COUNT(*) FROM workout_sets s "
        "JOIN workouts w ON w.id = s.workout_id WHERE w.user_id = ?",
        user_id);

    out->workouts_week = query_int(
        "SELECT COUNT(*) FROM workouts "
        "WHERE user_id = ? AND workout_date >= date('now', '-6 days')",
        user_id);

    out->last_date[0] = '\0';
    if (sqlite3_prepare_v2(db_handle(),
            "SELECT MAX(workout_date) FROM workouts WHERE user_id = ?",
            -1, &st, nullptr) != SQLITE_OK)
        return -1;
    sqlite3_bind_int(st, 1, user_id);
    if (sqlite3_step(st) == SQLITE_ROW) {
        d = sqlite3_column_text(st, 0);     
        if (d != nullptr) {
            strncpy(out->last_date, (const char *)d, sizeof(out->last_date) - 1);
            out->last_date[sizeof(out->last_date) - 1] = '\0';
        }
    }
    sqlite3_finalize(st);
    return 0;
}

int stats_personal_bests(int user_id, PersonalBest *out, int max)
{
    sqlite3_stmt *st;
    int n = 0;

    if (sqlite3_prepare_v2(db_handle(),
            "SELECT s.exercise_id, MAX(s.exercise_name), MAX(s.weight_kg) "
            "FROM workout_sets s "
            "JOIN workouts w ON w.id = s.workout_id "
            "WHERE w.user_id = ? "
            "GROUP BY s.exercise_id ORDER BY MAX(s.weight_kg) DESC",
            -1, &st, nullptr) != SQLITE_OK) {
        fprintf(stderr, "stats_personal_bests: %s\n", sqlite3_errmsg(db_handle()));
        return 0;
    }
    sqlite3_bind_int(st, 1, user_id);
    while (n < max && sqlite3_step(st) == SQLITE_ROW) {
        out[n].exercise_id = sqlite3_column_int(st, 0);
        strncpy(out[n].exercise, (const char *)sqlite3_column_text(st, 1),
                sizeof(out[n].exercise) - 1);
        out[n].exercise[sizeof(out[n].exercise) - 1] = '\0';
        out[n].weight = sqlite3_column_double(st, 2);
        n++;
    }
    sqlite3_finalize(st);
    return n;
}

int stats_weekly_volume(int user_id, WeeklyVolume *out, int max)
{
    sqlite3_stmt *st;
    int n = 0;

    if (sqlite3_prepare_v2(db_handle(),
            "SELECT strftime('%Y-W%W', w.workout_date) AS wk, "
            "       SUM(s.reps * s.weight_kg) "
            "FROM workout_sets s "
            "JOIN workouts w ON w.id = s.workout_id "
            "WHERE w.user_id = ? "
            "GROUP BY wk ORDER BY wk DESC LIMIT ?",
            -1, &st, nullptr) != SQLITE_OK)
        return 0;
    sqlite3_bind_int(st, 1, user_id);
    sqlite3_bind_int(st, 2, max);
    while (n < max && sqlite3_step(st) == SQLITE_ROW) {
        strncpy(out[n].week, (const char *)sqlite3_column_text(st, 0),
                sizeof(out[n].week) - 1);
        out[n].week[sizeof(out[n].week) - 1] = '\0';
        out[n].volume = sqlite3_column_double(st, 1);
        n++;
    }
    sqlite3_finalize(st);
    return n;
}
int stats_exercise_trend(int user_id, int exercise_id, TrendPoint *out, int max)
{
    sqlite3_stmt *st;
    int n = 0;

    if (sqlite3_prepare_v2(db_handle(),
            "SELECT wk, best FROM ("
            "  SELECT strftime('%Y-W%W', w.workout_date) AS wk, "
            "         MAX(s.weight_kg) AS best "
            "  FROM workout_sets s "
            "  JOIN workouts w ON w.id = s.workout_id "
            "  WHERE w.user_id = ? AND s.exercise_id = ? "
            "  GROUP BY wk ORDER BY wk DESC LIMIT ?) "
            "ORDER BY wk ASC",
            -1, &st, nullptr) != SQLITE_OK)
        return 0;
    sqlite3_bind_int(st, 1, user_id);
    sqlite3_bind_int(st, 2, exercise_id);
    sqlite3_bind_int(st, 3, max);
    while (n < max && sqlite3_step(st) == SQLITE_ROW) {
        strncpy(out[n].week, (const char *)sqlite3_column_text(st, 0),
                sizeof(out[n].week) - 1);
        out[n].week[sizeof(out[n].week) - 1] = '\0';
        out[n].weight = sqlite3_column_double(st, 1);
        n++;
    }
    sqlite3_finalize(st);
    return n;
}
