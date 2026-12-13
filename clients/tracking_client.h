#ifndef TRACKING_CLIENT_H
#define TRACKING_CLIENT_H

#include <drogon/drogon.h>
#include <drogon/utils/coroutine.h>
#include <string>
#include <vector>
#include "../db/workouts.h"
#include "../db/stats.h"

drogon::Task<int> tracking_add_sets(int user_id, std::string iso_date, int exercise_id,
                                    std::string exercise_name, int sets, int reps,
                                    double weight);
drogon::Task<int> tracking_list(int user_id, std::vector<WorkoutRow> &out, int limit);
drogon::Task<int> tracking_delete_group(int user_id, std::string iso_date,
                                        int exercise_id, int reps, double weight);
drogon::Task<int> tracking_stats(int user_id, Stats &out);
drogon::Task<int> tracking_bests(int user_id, std::vector<PersonalBest> &out);
drogon::Task<int> tracking_weekly(int user_id, int limit, std::vector<WeeklyVolume> &out);
drogon::Task<int> tracking_trend(int user_id, int exercise_id, std::vector<TrendPoint> &out);

#endif
