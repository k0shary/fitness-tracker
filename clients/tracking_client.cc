#include "tracking_client.h"
#include "service.h"
#include <stdio.h>
using namespace drogon;

static std::string base(void)
{
    return service_url("TRACKING_URL", "http://localhost:8083");
}

static std::map<std::string, std::string> user_query(int user_id)
{
    std::map<std::string, std::string> q;
    q["user_id"] = std::to_string(user_id);
    return q;
}

static bool ok_array(const ServiceReply &r)
{
    return r.status == 200 && r.json.isArray();
}

Task<int> tracking_add_sets(int user_id, std::string iso_date, int exercise_id,
                            std::string exercise_name, int sets, int reps, double weight)
{
    Json::Value b;
    b["user_id"] = user_id;
    b["date"] = iso_date;
    b["exercise_id"] = exercise_id;
    b["exercise_name"] = exercise_name;
    b["sets"] = sets;
    b["reps"] = reps;
    b["weight"] = weight;
    ServiceReply r = co_await service_post(base(), "/sets", b);
    if (r.status == 0 || r.status >= 500)
        co_return -1;
    co_return (r.status == 201) ? 0 : 1;
}

Task<int> tracking_list(int user_id, std::vector<WorkoutRow> &out, int limit)
{
    std::map<std::string, std::string> q = user_query(user_id);
    q["limit"] = std::to_string(limit);
    ServiceReply r = co_await service_get(base(), "/sets", q);
    if (!ok_array(r))
        co_return -1;
    for (Json::ArrayIndex i = 0; i < r.json.size(); i++) {
        const Json::Value &e = r.json[i];
        WorkoutRow w;
        w.sets = e["sets"].asInt();
        snprintf(w.date, sizeof(w.date), "%s", e["date"].asString().c_str());
        w.exercise_id = e["exercise_id"].asInt();
        snprintf(w.exercise, sizeof(w.exercise), "%s", e["exercise"].asString().c_str());
        w.reps = e["reps"].asInt();
        w.weight = e["weight"].asDouble();
        out.push_back(w);
    }
    co_return 0;
}

Task<int> tracking_delete_group(int user_id, std::string iso_date, int exercise_id,
                                int reps, double weight)
{
    Json::Value b;
    b["user_id"] = user_id;
    b["date"] = iso_date;
    b["exercise_id"] = exercise_id;
    b["reps"] = reps;
    b["weight"] = weight;
    ServiceReply r = co_await service_post(base(), "/sets/delete", b);
    if (r.status == 0 || r.status >= 500)
        co_return -1;
    co_return (r.status == 200) ? 0 : 1;
}

Task<int> tracking_stats(int user_id, Stats &out)
{
    ServiceReply r = co_await service_get(base(), "/stats", user_query(user_id));
    if (r.status != 200)
        co_return -1;
    out.total_sets = r.json["total_sets"].asInt();
    out.workouts_week = r.json["workouts_week"].asInt();
    snprintf(out.last_date, sizeof(out.last_date), "%s", r.json["last_date"].asString().c_str());
    co_return 0;
}

Task<int> tracking_bests(int user_id, std::vector<PersonalBest> &out)
{
    ServiceReply r = co_await service_get(base(), "/stats/bests", user_query(user_id));
    if (!ok_array(r))
        co_return -1;
    for (Json::ArrayIndex i = 0; i < r.json.size(); i++) {
        const Json::Value &e = r.json[i];
        PersonalBest p;
        p.exercise_id = e["exercise_id"].asInt();
        snprintf(p.exercise, sizeof(p.exercise), "%s", e["exercise"].asString().c_str());
        p.weight = e["weight"].asDouble();
        out.push_back(p);
    }
    co_return 0;
}

Task<int> tracking_weekly(int user_id, int limit, std::vector<WeeklyVolume> &out)
{
    std::map<std::string, std::string> q = user_query(user_id);
    q["limit"] = std::to_string(limit);
    ServiceReply r = co_await service_get(base(), "/stats/weekly", q);
    if (!ok_array(r))
        co_return -1;
    for (Json::ArrayIndex i = 0; i < r.json.size(); i++) {
        const Json::Value &e = r.json[i];
        WeeklyVolume w;
        snprintf(w.week, sizeof(w.week), "%s", e["week"].asString().c_str());
        w.volume = e["volume"].asDouble();
        out.push_back(w);
    }
    co_return 0;
}

Task<int> tracking_trend(int user_id, int exercise_id, std::vector<TrendPoint> &out)
{
    std::map<std::string, std::string> q = user_query(user_id);
    q["exercise_id"] = std::to_string(exercise_id);
    ServiceReply r = co_await service_get(base(), "/stats/trend", q);
    if (!ok_array(r))
        co_return -1;
    for (Json::ArrayIndex i = 0; i < r.json.size(); i++) {
        const Json::Value &e = r.json[i];
        TrendPoint t;
        snprintf(t.week, sizeof(t.week), "%s", e["week"].asString().c_str());
        t.weight = e["weight"].asDouble();
        out.push_back(t);
    }
    co_return 0;
}
