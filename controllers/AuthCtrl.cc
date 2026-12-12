#include "AuthCtrl.h"
#include <string>
#include "../db/workouts.h"
#include "../db/users.h"
#include "../db/stats.h"
#include <drogon/HttpRequest.h>
#include <drogon/HttpResponse.h>
#include <drogon/HttpViewData.h>
#include <iterator>
#include <sodium.h>
#include <sodium/crypto_pwhash.h>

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

void AuthCtrl::login(const HttpRequestPtr &req, Callback &&cb){
    std::string email = req -> getParameter("email");
    std::string pw = req -> getParameter("password");
    char hash[crypto_pwhash_STRBYTES];
    int id;

if (!user_find(email.c_str(), &id, hash, std::size(hash)) ||
    crypto_pwhash_str_verify(hash, pw.c_str(), pw.size()) != 0) {

    cb(render("loginPage", "Invalid email or password"));
    return;
}

req->session()->insert("user_id", id);
cb(HttpResponse::newRedirectionResponse("/dashboard"));
}

void AuthCtrl::doRegister(const HttpRequestPtr &req, Callback &&cb)
{
    std::string username= req->getParameter("username");
    std::string email = req->getParameter("email");
    std::string pw = req->getParameter("password");
    char hash[crypto_pwhash_STRBYTES];

    if (username.empty() || email.empty() ||  pw.size() < 8) {
        cb(render("registerPage", "username and email required, password min 8 characters."));
        return;
    }
    if (crypto_pwhash_str(hash, pw.c_str(), pw.size(),
                          crypto_pwhash_OPSLIMIT_INTERACTIVE,
                          crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0) {
        cb(render("registerPage", "Error, try again"));
        return;
    }

    if (user_create(username.c_str(),email.c_str(), hash) != 0) {
        cb(render("registerPage", "username or email already registered."));
        return;
    }
    cb(HttpResponse::newRedirectionResponse("/login"));
}


void AuthCtrl::logout(const HttpRequestPtr &req, Callback &&cb){
    req->session()->clear();
    cb(HttpResponse::newRedirectionResponse("/"));
}

void AuthCtrl::dashboard(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = req->session()->get<int>("user_id");
    WorkoutRow rows[5];
    int n = workout_list(user_id, rows, 5);
    Stats stats;
    stats_get(user_id, &stats);
    char username[64];
    user_username(user_id, username, sizeof(username));

    HttpViewData data;
    data.insert("rows", std::vector<WorkoutRow>(rows, rows + n));
    data.insert("total_sets", std::to_string(stats.total_sets));
    data.insert("workouts_week", std::to_string(stats.workouts_week));
    data.insert("username", std::string(username));
    data.insert("last_date", std::string(stats.last_date));
    data.insert("notice", std::string());
    cb(HttpResponse::newHttpViewResponse("dashboard", data));
}
