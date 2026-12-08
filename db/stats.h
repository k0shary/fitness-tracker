#ifndef STATS_H
#define STATS_H

class Stats {
public:
    int  total_sets;
    int  workouts_week;     
    char last_date[16];     
};

int stats_get(int user_id, Stats *out);

#endif
