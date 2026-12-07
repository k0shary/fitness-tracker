#ifndef WORKOUTCTRL_H
#define WORKOUTCTRL_H

#include <drogon/HttpController.h>
#include <functional>
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class WorkoutCtrl : public HttpController<WorkoutCtrl>
{
public:
    void list(const HttpRequestPtr &req, Callback &&cb);
    void add(const HttpRequestPtr &req, Callback &&cb);
    void remove(const HttpRequestPtr &req, Callback &&cb);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(WorkoutCtrl::list,   "/workouts",        Get,  "AuthFilter");
    ADD_METHOD_TO(WorkoutCtrl::add,    "/workouts",        Post, "AuthFilter");
    ADD_METHOD_TO(WorkoutCtrl::remove, "/workouts/delete", Post, "AuthFilter");
    METHOD_LIST_END
};

#endif
