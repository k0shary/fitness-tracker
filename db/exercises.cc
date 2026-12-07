#include "exercises.h"
#include "db.h"
#include <string.h>

//copies text from database into character array
//and ensures the destination always ends with a null terminator
//so the program doesnt treat text after string as part of the text
static void copy_text(char *dst, int size, const unsigned char *src)
{
    if (src == nullptr)
        src = (const unsigned char *)"";
    strncpy(dst, (const char *)src, size - 1);
    dst[size - 1] = '\0';
}

int exercise_list(struct Exercise *out, int max)
{
    sqlite3_stmt *st;
    int n = 0;

    if (sqlite3_prepare_v2(db_handle(),
            "SELECT id, name, muscle_group, description "
            "FROM exercises ORDER BY muscle_group, name",
            -1, &st, nullptr) != SQLITE_OK)
        return 0;

    while (n < max && sqlite3_step(st) == SQLITE_ROW) {
        out[n].id = sqlite3_column_int(st, 0);
        copy_text(out[n].name, sizeof(out[n].name), sqlite3_column_text(st, 1));
        copy_text(out[n].muscle_group, sizeof(out[n].muscle_group), sqlite3_column_text(st, 2));
        copy_text(out[n].description, sizeof(out[n].description), sqlite3_column_text(st, 3));
        n++;
    }
    sqlite3_finalize(st);
    return n;
}
