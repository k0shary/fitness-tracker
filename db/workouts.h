#ifndef WORKOUTS_H
#define WORKOUTS_H

class WorkoutRow {
public:
    int    sets;
    int    exercise_id;
    char   date[16];
    char   exercise[64];
    int    reps;
    double weight;
};

/* deletes all of the user's sets matching this group, returns 0 on success */
int workout_delete_group(int user_id, const char *date, int exercise_id,
                         int reps, double weight);

int workout_add_set(int user_id, const char *date, int exercise_id,
                    int reps, double weight);

//newest first, returns number of rows
int workout_list(int user_id, WorkoutRow *out, int max);

int workout_delete_set(int user_id, int set_id);

#endif
