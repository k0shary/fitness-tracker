#include "users.h"
#include "db.h"
#include <string.h>
#include<iostream>

int user_create(const char *username, const char *email, const char *hash)
{
    sqlite3_stmt *st;
    int rc;

    rc = sqlite3_prepare_v2(db_handle(),
        "INSERT INTO users (username, email, password_hash) VALUES (?, ?, ?)",
        -1, &st, nullptr);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "user_create prepare: %s\n", sqlite3_errmsg(db_handle()));
        return -1;
    }

    sqlite3_bind_text(st, 1, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 2, email, -1, SQLITE_STATIC);
    sqlite3_bind_text(st, 3, hash, -1, SQLITE_STATIC);
    rc = sqlite3_step(st);
    if (rc != SQLITE_DONE)
        fprintf(stderr, "user_create step: %s\n", sqlite3_errmsg(db_handle()));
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

int user_username(int id, char *out, int out_size)
{
    sqlite3_stmt *st;
    int found = 0;

    out[0] = '\0';
    if (sqlite3_prepare_v2(db_handle(),
            "SELECT username FROM users WHERE id = ?",
            -1, &st, nullptr) != SQLITE_OK)
        return 0;

    sqlite3_bind_int(st, 1, id);
    if (sqlite3_step(st) == SQLITE_ROW) {
        const unsigned char *u = sqlite3_column_text(st, 0);
        if (u != nullptr) {
            strncpy(out, (const char *)u, out_size - 1);
            out[out_size - 1] = '\0';
            found = 1;
        }
    }
    sqlite3_finalize(st);
    return found;
}
