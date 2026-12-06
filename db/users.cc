#include "users.h"
#include "db.h"
#include <string.h>

int user_create(const char *username, const char *email, const char *hash)
{
    sqlite3_stmt *st;
    int rc;

    rc = sqlite3_prepare_v2(db_handle(),
        "INSERT INTO users (username, email, password_hash) VALUES (?, ?)",
        -1, &st, NULL);
    if (rc != SQLITE_OK)
        return -1;

    sqlite3_bind_text(st, 1, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 2, email, -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 3, hash, -1, SQLITE_STATIC);
    rc = sqlite3_step(st);
    sqlite3_finalize(st);

    return (rc == SQLITE_DONE) ? 0 : -1;
}

int user_find(const char *email, int *id, char *hash, int hash_size)
{
    sqlite3_stmt *st;
    int found = 0;

    if (sqlite3_prepare_v2(db_handle(),
            "SELECT id, password_hash FROM users WHERE email = ?",
            -1, &st, NULL) != SQLITE_OK)
        return 0;

    sqlite3_bind_text(st, 1, email, -1, SQLITE_STATIC);
    if (sqlite3_step(st) == SQLITE_ROW) {
        *id = sqlite3_column_int(st, 0);
        strncpy(hash, (const char *)sqlite3_column_text(st, 1), hash_size - 1);
        hash[hash_size - 1] = '\0';
        found = 1;
    }
    sqlite3_finalize(st);
    return found;
}
