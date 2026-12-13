#include "WorkoutCtrl.h"
#include "../clients/catalogue_client.h"
#include "../clients/tracking_client.h"
#include <stdlib.h>
#include <string>
#include <time.h>
#include <vector>

Task<HttpResponsePtr> WorkoutCtrl::list(HttpRequestPtr req)
{
    int user_id = req->session()->get<int>("user_id");
    std::vector<Exercise> ex;
    std::vector<WorkoutRow> rows;
    int rc1 = co_await catalogue_list(ex);
    int rc2 = co_await tracking_list(user_id, rows, 500);

    char today[16];
    time_t now = time(nullptr);
    strftime(today, sizeof(today), "%Y-%m-%d", localtime(&now));
    int selected = atoi(req->getParameter("exercise").c_str());

    std::string notice;
    if (!req->getParameter("error").empty())
        notice = "Could not save the sets. Check the values and try again.";
    else if (rc1 != 0)
        notice = "The exercise catalogue is unavailable, so new sets cannot be logged right now.";
    else if (rc2 != 0)
        notice = "Your workout history is temporarily unavailable.";

    HttpViewData data;
    data.insert("title", std::string("Workouts"));
    data.insert("notice", notice);
    data.insert("exercises", ex);
    data.insert("rows", rows);
    data.insert("today", std::string(today));
    data.insert("selected", selected);
    co_return HttpResponse::newHttpViewResponse("workoutList", data);
}

Task<HttpResponsePtr> WorkoutCtrl::add(HttpRequestPtr req)
{
    int user_id = req->session()->get<int>("user_id");
    std::string date = req->getParameter("date");
    int exercise_id = atoi(req->getParameter("exercise_id").c_str());
    int reps = atoi(req->getParameter("reps").c_str());
    double weight = atof(req->getParameter("weight").c_str());
    int sets = atoi(req->getParameter("sets").c_str());
    if (sets < 1) sets = 1;
    if (sets > 20) sets = 20;

    bool saved = false;
    if (date.size() == 10 && exercise_id > 0 &&
        reps > 0 && reps <= 1000 && weight >= 0 && weight <= 1000) {
        std::vector<Exercise> ex;
        if (co_await catalogue_list(ex) == 0) {
            for (size_t i = 0; i < ex.size(); i++) {
                if (ex[i].id == exercise_id) {
                    int rc = co_await tracking_add_sets(user_id, date, exercise_id,
                                 std::string(ex[i].name), sets, reps, weight);
                    saved = (rc == 0);
                    break;
                }
            }
        }
    }
    co_return HttpResponse::newRedirectionResponse(saved ? "/workouts" : "/workouts?error=1");
}

Task<HttpResponsePtr> WorkoutCtrl::remove(HttpRequestPtr req)
{
    int user_id = req->session()->get<int>("user_id");
    std::string date = req->getParameter("date");
    int exercise_id = atoi(req->getParameter("exercise_id").c_str());
    int reps = atoi(req->getParameter("reps").c_str());
    double weight = atof(req->getParameter("weight").c_str());

    int rc = co_await tracking_delete_group(user_id, date, exercise_id, reps, weight);
    co_return HttpResponse::newRedirectionResponse(rc == 0 ? "/workouts" : "/workouts?error=1");
}
