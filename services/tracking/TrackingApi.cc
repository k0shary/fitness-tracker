#include "TrackingApi.h"
#include "../../db/workouts.h"
#include "../../db/stats.h"
#include <stdlib.h>
#include <string>

///https respone with json data
static HttpResponsePtr reply(HttpStatusCode code, const Json::Value &v)
{
    HttpResponsePtr r = HttpResponse::newHttpJsonResponse(v);
    r->setStatusCode(code);
    return r;
}

static HttpResponsePtr fail(HttpStatusCode code, const char *msg)
{
    Json::Value v;
    v["error"] = msg;
    return reply(code, v);
}

static int int_param(const HttpRequestPtr &req, const char *name, int fallback)
{
    std::string s = req->getParameter(name);
    return s.empty() ? fallback : atoi(s.c_str());
}

void TrackingApi::addSets(const HttpRequestPtr &req, Callback &&cb)
{
    std::shared_ptr<Json::Value> j = req->getJsonObject();
    if (!j || !j->isObject()) {
        cb(fail(k400BadRequest, "JSON body required"));
        return;
    }
    int user_id = (*j)["user_id"].asInt();
    std::string date = (*j)["date"].asString();
    int exercise_id = (*j)["exercise_id"].asInt();
    std::string name = (*j)["exercise_name"].asString();
    int sets = (*j)["sets"].asInt();
    int reps = (*j)["reps"].asInt();
    double weight = (*j)["weight"].asDouble();

    if (user_id <= 0 || date.size() != 10 || exercise_id <= 0 ||
        name.empty() || name.size() >= 64 ||
        sets < 1 || sets > 20 || reps < 1 || reps > 1000 ||
        weight < 0 || weight > 1000) {
        cb(fail(k400BadRequest, "invalid values"));
        return;
    }
    for (int i = 0; i < sets; i++) {
        if (workout_add_set(user_id, date.c_str(), exercise_id,
                            name.c_str(), reps, weight) != 0) {
            cb(fail(k500InternalServerError, "database error"));
            return;
        }
    }
    Json::Value ok;
    ok["added"] = sets;
    cb(reply(k201Created, ok));
}

void TrackingApi::listSets(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = int_param(req, "user_id", 0);
    int limit = int_param(req, "limit", 100);
    if (user_id <= 0) { cb(fail(k400BadRequest, "user_id required")); return; }
    if (limit < 1) limit = 1;
    if (limit > 500) limit = 500;

    WorkoutRow rows[500];
    int n = workout_list(user_id, rows, limit);
    Json::Value arr(Json::arrayValue);
    for (int i = 0; i < n; i++) {
        Json::Value o;
        o["sets"] = rows[i].sets;
        o["date"] = rows[i].date;
        o["exercise_id"] = rows[i].exercise_id;
        o["exercise"] = rows[i].exercise;
        o["reps"] = rows[i].reps;
        o["weight"] = rows[i].weight;
        arr.append(o);
    }
    cb(reply(k200OK, arr));
}

void TrackingApi::deleteSets(const HttpRequestPtr &req, Callback &&cb)
{
    std::shared_ptr<Json::Value> j = req->getJsonObject();
    if (!j || !j->isObject()) {
        cb(fail(k400BadRequest, "JSON body required"));
        return;
    }
    int user_id = (*j)["user_id"].asInt();
    std::string date = (*j)["date"].asString();
    int exercise_id = (*j)["exercise_id"].asInt();
    int reps = (*j)["reps"].asInt();
    double weight = (*j)["weight"].asDouble();
    if (user_id <= 0 || date.size() != 10) {
        cb(fail(k400BadRequest, "invalid values"));
        return;
    }
    if (workout_delete_group(user_id, date.c_str(), exercise_id, reps, weight) != 0) {
        cb(fail(k500InternalServerError, "database error"));
        return;
    }
    Json::Value ok;
    ok["status"] = "deleted";
    cb(reply(k200OK, ok));
}

void TrackingApi::stats(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = int_param(req, "user_id", 0);
    if (user_id <= 0) { cb(fail(k400BadRequest, "user_id required")); return; }

    Stats s = Stats();
    stats_get(user_id, &s);
    Json::Value o;
    o["total_sets"] = s.total_sets;
    o["workouts_week"] = s.workouts_week;
    o["last_date"] = s.last_date;
    cb(reply(k200OK, o));
}

void TrackingApi::bests(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = int_param(req, "user_id", 0);
    if (user_id <= 0) { cb(fail(k400BadRequest, "user_id required")); return; }

    PersonalBest pb[100];
    int n = stats_personal_bests(user_id, pb, 100);
    Json::Value arr(Json::arrayValue);
    for (int i = 0; i < n; i++) {
        Json::Value o;
        o["exercise_id"] = pb[i].exercise_id;
        o["exercise"] = pb[i].exercise;
        o["weight"] = pb[i].weight;
        arr.append(o);
    }
    cb(reply(k200OK, arr));
}

void TrackingApi::weekly(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = int_param(req, "user_id", 0);
    int limit = int_param(req, "limit", 8);
    if (user_id <= 0) { cb(fail(k400BadRequest, "user_id required")); return; }
    if (limit < 1) limit = 1;
    if (limit > 52) limit = 52;

    WeeklyVolume wv[52];
    int n = stats_weekly_volume(user_id, wv, limit);
    Json::Value arr(Json::arrayValue);
    for (int i = 0; i < n; i++) {
        Json::Value o;
        o["week"] = wv[i].week;
        o["volume"] = wv[i].volume;
        arr.append(o);
    }
    cb(reply(k200OK, arr));
}

void TrackingApi::trend(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = int_param(req, "user_id", 0);
    int exercise_id = int_param(req, "exercise_id", 0);
    if (user_id <= 0 || exercise_id <= 0) {
        cb(fail(k400BadRequest, "user_id and exercise_id required"));
        return;
    }
    TrendPoint tp[52];
    int n = stats_exercise_trend(user_id, exercise_id, tp, 52);
    Json::Value arr(Json::arrayValue);
    for (int i = 0; i < n; i++) {
        Json::Value o;
        o["week"] = tp[i].week;
        o["weight"] = tp[i].weight;
        arr.append(o);
    }
    cb(reply(k200OK, arr));
}

void TrackingApi::health(const HttpRequestPtr &req, Callback &&cb)
{
    Json::Value o;
    o["status"] = "ok";
    cb(reply(k200OK, o));
}
