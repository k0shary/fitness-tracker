#include "stats.h"
#include "db.h"
#include <string.h>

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
