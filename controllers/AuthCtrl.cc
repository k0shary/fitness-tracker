#include "AuthCtrl.h"
#include "../db/users.h"
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpViewData.h>
#include <sodium.h>

static HttpResponsePtr render(const char *view, const char *error){
    HttpViewData data;
    data.insert("error", std::string(error));
    return HttpResponse::newHttpViewResponse(view, data);
}

void AuthCtrl::loginPage(const HttpRequestPtr &req, Callback &&cb){
    cb(render("loginPage", ""));
}

void AuthCtrl::registerPage(const HttpRequestPtr &req, Callback &&cb){
    cb(render("registerPage", ""));
}



void AuthCtrl::logout(const HttpRequestPtr &req, Callback &&cb){
    req->session()->clear();
    cb(HttpResponse::newRedirectionResponse("/"));
}

void AuthCtrl::dashboard(const HttpRequestPtr &req, Callback &&cb){
    cb(render("dashboard", ""));
}

