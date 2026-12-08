#ifndef STATS_H
#define STATS_H

class Stats {
public:
    int  total_sets;
    int  workouts_week;     
    char last_date[16];     
};

int stats_get(int user_id, Stats *out);

class PersonalBest {
public:
    int    exercise_id;
    char   exercise[64];
    double weight;
};

class TrendPoint {
public:
    char   week[16];
    double weight;     
};

class WeeklyVolume {
public:
    char   week[16];     
    double volume;       /// sum of reps * weight in kg
};

int stats_exercise_trend(int user_id, int exercise_id, TrendPoint *out, int max);

/// best weight per exercise, heaviest first, returns number of rows 
int stats_personal_bests(int user_id, PersonalBest *out, int max);

///newest week first, returns number of rows 
int stats_weekly_volume(int user_id, WeeklyVolume *out, int max);
#endif
