#ifndef EXERCISECTRL_H
#define EXERCISECTRL_H

#include <drogon/HttpController.h>
#include <functional>
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class ExerciseCtrl : public HttpController<ExerciseCtrl>
{
public:
    void list(const HttpRequestPtr &req, Callback &&cb);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(ExerciseCtrl::list, "/exercises", Get, "AuthFilter");
    METHOD_LIST_END
};

#endif
