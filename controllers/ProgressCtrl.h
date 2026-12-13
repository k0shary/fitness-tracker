#ifndef PROGRESSCTRL_H
#define PROGRESSCTRL_H

#include <drogon/HttpController.h>
#include <drogon/utils/coroutine.h>
#include <functional>
#include "../clients/catalogue_client.h"
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class ProgressCtrl : public HttpController<ProgressCtrl>
{
public:
    Task<HttpResponsePtr> show(HttpRequestPtr req);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(ProgressCtrl::show, "/progress", Get, "AuthFilter");
    METHOD_LIST_END
};

#endif
