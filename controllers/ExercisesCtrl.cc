#include "ExercisesCtrl.h"
#include "../clients/catalogue_client.h"
#include <vector>

Task<HttpResponsePtr> ExerciseCtrl::list(HttpRequestPtr req)
{
    std::vector<Exercise> v;

    if (co_await catalogue_list(v) != 0) {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k503ServiceUnavailable);
        resp->setBody("The exercise catalogue is temporarily unavailable.");
        co_return resp;
    }

    HttpViewData data;
    data.insert("title", std::string("Exercises"));
    data.insert("exercises", v);
    data.insert("notice", std::string());
    co_return HttpResponse::newHttpViewResponse("exerciseList", data);
}
