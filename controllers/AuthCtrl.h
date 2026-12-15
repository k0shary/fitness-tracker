#ifndef AUTHCTRL_H
#define AUTHCTRL_H

#include <drogon/HttpController.h>
#include <drogon/utils/coroutine.h>
#include <functional>
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class AuthCtrl : public HttpController<AuthCtrl>
{
public:
    void loginPage(const HttpRequestPtr &req, Callback &&cb);
    void registerPage(const HttpRequestPtr &req, Callback &&cb);
    void logout(const HttpRequestPtr &req, Callback &&cb);
    Task<HttpResponsePtr> login(HttpRequestPtr req);
    Task<HttpResponsePtr> doRegister(HttpRequestPtr req);
    Task<HttpResponsePtr> dashboard(HttpRequestPtr req);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(AuthCtrl::loginPage,    "/",          Get);
    ADD_METHOD_TO(AuthCtrl::loginPage,    "/login",     Get);
    ADD_METHOD_TO(AuthCtrl::login,        "/login",     Post);
    ADD_METHOD_TO(AuthCtrl::registerPage, "/register",  Get);
    ADD_METHOD_TO(AuthCtrl::doRegister,   "/register",  Post);
    ADD_METHOD_TO(AuthCtrl::logout,       "/logout",    Post);
    ADD_METHOD_TO(AuthCtrl::dashboard,    "/dashboard", Get, "AuthFilter");
    METHOD_LIST_END
};

#endif
