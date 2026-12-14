#ifndef USERS_H
#define USERS_H
#define USERS_SCHEMA \
    "CREATE TABLE IF NOT EXISTS users (" \
    " id INTEGER PRIMARY KEY AUTOINCREMENT," \
    " username TEXT UNIQUE NOT NULL," \
    " email TEXT UNIQUE NOT NULL," \
    " password_hash TEXT NOT NULL);"
int user_create(const char *username, const char *email, const char *hash);
int user_find(const char *email, int *id, char *hash, int hash_size);
int user_username(int id, char *out, int out_size);

#endif
