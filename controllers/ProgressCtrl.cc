#include "ProgressCtrl.h"
#include "../clients/catalogue_client.h"
#include "../clients/tracking_client.h"
#include <stdlib.h>
#include <string>
#include <vector>

Task<HttpResponsePtr> ProgressCtrl::show(HttpRequestPtr req)
{
    int user_id = req->session()->get<int>("user_id");
    std::vector<PersonalBest> pb;
    std::vector<WeeklyVolume> wv;
    std::vector<Exercise> ex;
    std::vector<TrendPoint> tp;

    int r1 = co_await tracking_bests(user_id, pb);
    int r2 = co_await tracking_weekly(user_id, 8, wv);
    int r3 = co_await catalogue_list(ex);

    int selected = atoi(req->getParameter("exercise").c_str());
    if (selected <= 0 && !pb.empty())
        selected = pb[0].exercise_id;
    int r4 = 0;
    if (selected > 0)
        r4 = co_await tracking_trend(user_id, selected, tp);

    std::string notice;
    if (r1 != 0 || r2 != 0 || r4 != 0)
        notice = "Progress data is temporarily unavailable.";
    else if (r3 != 0)
        notice = "The exercise list is temporarily unavailable.";

    HttpViewData data;
    data.insert("title", std::string("Progress"));
    data.insert("notice", notice);
    data.insert("bests", pb);
    data.insert("weeks", wv);
    data.insert("exercises", ex);
    data.insert("trend", tp);
    data.insert("selected", selected);
    co_return HttpResponse::newHttpViewResponse("progress", data);
}
