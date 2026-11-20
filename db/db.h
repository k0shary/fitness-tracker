#ifndef DB_H
#define DB_H
#include <sqlite3.h>
int db_open(const char *path);
sqlite3 *db_handle(void);
#endif
