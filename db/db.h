#ifndef DB_H
#define DB_H
#include <sqlite3.h>
int db_open(const char *path);
int db_open_schema(const char *path, const char *schema);
sqlite3 *db_handle(void);
#endif
