#include "ProgressCtrl.h"
#include "../db/stats.h"
#include "../db/exercises.h"
#include <stdlib.h>
#include <vector>

void ProgressCtrl::show(const HttpRequestPtr &req, Callback &&cb)
{
    int user_id = req->session()->get<int>("user_id");
    PersonalBest pb[100];
    WeeklyVolume wv[8];
    Exercise ex[100];
    TrendPoint tp[52];
    int npb = stats_personal_bests(user_id, pb, 100);
    int nwv = stats_weekly_volume(user_id, wv, 8);
    int ne = exercise_list(ex, 100);

    int selected = atoi(req->getParameter("exercise").c_str());
    if (selected <= 0 && npb > 0)
        selected = pb[0].exercise_id;      
    int ntp = (selected > 0) ? stats_exercise_trend(user_id, selected, tp, 52) : 0;

    HttpViewData data;
    data.insert("bests", std::vector<PersonalBest>(pb, pb + npb));
    data.insert("weeks", std::vector<WeeklyVolume>(wv, wv + nwv));
    data.insert("exercises", std::vector<Exercise>(ex, ex + ne));
    data.insert("trend", std::vector<TrendPoint>(tp, tp + ntp));
    data.insert("selected", selected);
    cb(HttpResponse::newHttpViewResponse("progress", data));
}
