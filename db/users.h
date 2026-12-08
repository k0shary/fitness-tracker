#ifndef USERS_H
#define USERS_H

int user_create(const char *username, const char *email, const char *hash);
int user_find(const char *email, int *id, char *hash, int hash_size);
int user_username(int id, char *out, int out_size);

#endif
