#ifndef WORKOUTS_H
#define WORKOUTS_H

#define TRACKING_SCHEMA \
    "CREATE TABLE IF NOT EXISTS workouts (" \
    " id INTEGER PRIMARY KEY AUTOINCREMENT," \
    " user_id INTEGER NOT NULL," \
    " workout_date TEXT NOT NULL," \
    " notes TEXT);" \
    "CREATE TABLE IF NOT EXISTS workout_sets (" \
    " id INTEGER PRIMARY KEY AUTOINCREMENT," \
    " workout_id INTEGER NOT NULL REFERENCES workouts(id) ON DELETE CASCADE," \
    " exercise_id INTEGER NOT NULL," \
    " exercise_name TEXT NOT NULL," \
    " reps INTEGER NOT NULL," \
    " weight_kg REAL NOT NULL);"

class WorkoutRow {
public:
    int    sets;
    int    exercise_id;
    char   date[16];
    char   exercise[64];
    int    reps;
    double weight;
};

int workout_list(int user_id, WorkoutRow *out, int max);

int workout_add_set(int user_id,
                    const char *date,
                    int exercise_id,
                    const char *exercise_name,
                    int reps, double weight);

int workout_delete_group(int user_id,
                        const char *date,
                        int exercise_id,
                        int reps, double weight);

#endif
