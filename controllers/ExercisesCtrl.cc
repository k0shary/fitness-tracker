#include "ExercisesCtrl.h"
#include "../db/exercises.h"
#include <vector>

void ExerciseCtrl::list(const HttpRequestPtr &req, Callback &&cb)
{
    //retreive from db
    
    struct Exercise rows[100];
    int n = exercise_list(rows, 100);

    std::vector<Exercise> v(rows, rows + n);
    HttpViewData data;
    data.insert("exercises", v);
    cb(HttpResponse::newHttpViewResponse("exerciseList", data));
}
