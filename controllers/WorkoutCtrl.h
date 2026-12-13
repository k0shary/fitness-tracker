#ifndef WORKOUTCTRL_H
#define WORKOUTCTRL_H

#include <drogon/HttpController.h>
#include <drogon/utils/coroutine.h>
using namespace drogon;

class WorkoutCtrl : public HttpController<WorkoutCtrl>
{
public:
    Task<HttpResponsePtr> list(HttpRequestPtr req);
    Task<HttpResponsePtr> add(HttpRequestPtr req);
    Task<HttpResponsePtr> remove(HttpRequestPtr req);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(WorkoutCtrl::list,   "/workouts",        Get,  "AuthFilter");
    ADD_METHOD_TO(WorkoutCtrl::add,    "/workouts",        Post, "AuthFilter");
    ADD_METHOD_TO(WorkoutCtrl::remove, "/workouts/delete", Post, "AuthFilter");
    METHOD_LIST_END
};

#endif
