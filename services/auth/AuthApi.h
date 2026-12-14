#ifndef AUTHAPI_H
#define AUTHAPI_H

#include <drogon/HttpController.h>
#include <functional>
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class AuthApi : public HttpController<AuthApi>
{
public:
    void registerUser(const HttpRequestPtr &req, Callback &&cb);
    void verify(const HttpRequestPtr &req, Callback &&cb);
    void health(const HttpRequestPtr &req, Callback &&cb);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AuthApi::registerUser, "/register", Post);
    ADD_METHOD_TO(AuthApi::verify,       "/verify",   Post);
    ADD_METHOD_TO(AuthApi::health,       "/health",   Get);
    METHOD_LIST_END
};

#endif
