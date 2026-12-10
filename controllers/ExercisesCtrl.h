#ifndef EXERCISESCTRL_H
#define EXERCISESCTRL_H

#include <drogon/drogon.h>
#include <drogon/utils/coroutine.h>
#include <drogon/HttpController.h>

using namespace drogon;

class ExerciseCtrl : public HttpController<ExerciseCtrl>
{
public:
    Task<HttpResponsePtr> list(HttpRequestPtr req);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(ExerciseCtrl::list, "/exercises", Get, "AuthFilter");
    METHOD_LIST_END
};

#endif
