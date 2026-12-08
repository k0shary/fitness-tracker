#ifndef PROGRESSCTRL_H
#define PROGRESSCTRL_H

#include <drogon/HttpController.h>
#include <functional>
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class ProgressCtrl : public HttpController<ProgressCtrl>
{
public:
    void show(const HttpRequestPtr &req, Callback &&cb);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(ProgressCtrl::show, "/progress", Get, "AuthFilter");
    METHOD_LIST_END
};

#endif
