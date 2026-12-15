#include "AuthCtrl.h"
#include "../clients/auth_client.h"
#include "../clients/tracking_client.h"
#include <string>
#include <vector>

static HttpResponsePtr render(const char *view, const std::string &error)
{
    HttpViewData data;
    data.insert("error", error);
    return HttpResponse::newHttpViewResponse(view, data);
}

void AuthCtrl::loginPage(const HttpRequestPtr &req, Callback &&cb)
{
    cb(render("loginPage", ""));
}

void AuthCtrl::registerPage(const HttpRequestPtr &req, Callback &&cb)
{
    cb(render("registerPage", ""));
}

void AuthCtrl::logout(const HttpRequestPtr &req, Callback &&cb)
{
    req->session()->clear();
    cb(HttpResponse::newRedirectionResponse("/"));
}

Task<HttpResponsePtr> AuthCtrl::login(HttpRequestPtr req)
{
    std::string email = req->getParameter("email");
    std::string pw = req->getParameter("password");
    int id = 0;
    std::string username;

    int rc = co_await auth_verify(email, pw, id, username);
    if (rc == -1)
        co_return render("loginPage", "Login is temporarily unavailable. Please try again later.");
    if (rc != 0)
        co_return render("loginPage", "Invalid email or password");

    req->session()->insert("user_id", id);
    req->session()->insert("username", username);
    co_return HttpResponse::newRedirectionResponse("/dashboard");
}

Task<HttpResponsePtr> AuthCtrl::doRegister(HttpRequestPtr req)
{
    std::string username = req->getParameter("username");
    std::string email = req->getParameter("email");
    std::string pw = req->getParameter("password");
    std::string error;

    int rc = co_await auth_register(username, email, pw, error);
    if (rc == -1)
        co_return render("registerPage", "Registration is temporarily unavailable. Please try again later.");
    if (rc != 0)
        co_return render("registerPage", error);
    co_return HttpResponse::newRedirectionResponse("/login");
}

Task<HttpResponsePtr> AuthCtrl::dashboard(HttpRequestPtr req)
{
    int user_id = req->session()->get<int>("user_id");
    std::vector<WorkoutRow> rows;
    Stats stats = Stats();
    int r1 = co_await tracking_list(user_id, rows, 5);
    int r2 = co_await tracking_stats(user_id, stats);

    HttpViewData data;
    data.insert("title", std::string("Dashboard"));
    data.insert("notice", (r1 != 0 || r2 != 0)
        ? std::string("Workout data is temporarily unavailable.")
        : std::string());
    data.insert("username", req->session()->get<std::string>("username"));
    data.insert("rows", rows);
    data.insert("total_sets", std::to_string(stats.total_sets));
    data.insert("workouts_week", std::to_string(stats.workouts_week));
    data.insert("last_date", std::string(stats.last_date));
    co_return HttpResponse::newHttpViewResponse("dashboard", data);
}
