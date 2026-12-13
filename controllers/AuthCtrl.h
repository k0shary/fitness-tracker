#ifndef AUTHCTRL_H
#define AUTHCTRL_H

#include <drogon/HttpController.h>
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <functional>
#include <drogon/utils/coroutine.h>
#include "../filters/AuthFilter.h"
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

///shortcut for http response call back
class AuthCtrl : public HttpController<AuthCtrl>
{
    public:
        void loginPage(const HttpRequestPtr &req, Callback &&cb);
        void login(const HttpRequestPtr &req, Callback &&cb);
        void registerPage(const HttpRequestPtr &req, Callback &&cb);
        void doRegister(const HttpRequestPtr &req, Callback &&cb);
        void logout(const HttpRequestPtr &req, Callback &&cb);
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
