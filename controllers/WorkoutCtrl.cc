#include "WorkoutCtrl.h"
#include "../clients/catalogue_client.h"
#include "../db/workouts.h"
#include "../db/exercises.h"
#include <stdlib.h>
#include <vector>
#include <time.h>
#include <iostream>

Task<HttpResponsePtr> WorkoutCtrl::list(HttpRequestPtr req)
{
    int user_id = req->session()->get<int>("user_id");

    std::vector<Exercise> ex;
    int rc = co_await catalogue_list(ex);

    WorkoutRow rows[500];
    int nr = workout_list(user_id, rows, 500);

    char today[16];
    time_t now = time(nullptr);
    strftime(today, sizeof(today), "%d-%m-%Y", localtime(&now));
    int selected = atoi(req->getParameter("exercise").c_str());

    HttpViewData data;
    data.insert("title", std::string("Workouts"));
    data.insert("notice", rc != 0
        ? std::string("The exercise catalogue is unavailable, so new sets cannot be logged right now.")
        : std::string());
    data.insert("exercises", ex);
    data.insert("rows", std::vector<WorkoutRow>(rows, rows + nr));
    data.insert("today", std::string(today));
    data.insert("selected", selected);
    co_return HttpResponse::newHttpViewResponse("workoutList", data);
}

void WorkoutCtrl::add(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = req->session()->get<int>("user_id");
    std::string date = req->getParameter("date");
    int exercise_id = atoi(req->getParameter("exercise_id").c_str());
    int reps = atoi(req->getParameter("reps").c_str());
    double weight = atof(req->getParameter("weight").c_str());
    int sets = atoi(req->getParameter("sets").c_str());

    if (sets < 1) sets = 1;
    if (sets > 20) sets = 20;

    if (date.size() == 10 && exercise_id > 0 && 
            reps > 0 && reps <= 1000
            && weight >= 0 && weight <= 1000) {
        for (int i = 0; i < sets; i++)
            workout_add_set(user_id, date.c_str(), exercise_id, "unknown", reps, weight);
    }
    cb(HttpResponse::newRedirectionResponse("/workouts"));
}

void WorkoutCtrl::remove(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = req->session()->get<int>("user_id");
    std::string date = req->getParameter("date");
    int exercise_id = atoi(req->getParameter("exercise_id").c_str());
    int reps = atoi(req->getParameter("reps").c_str());
    double weight = atof(req->getParameter("weight").c_str());

    workout_delete_group(user_id, date.c_str(), exercise_id, reps, weight);
    cb(HttpResponse::newRedirectionResponse("/workouts"));
}
