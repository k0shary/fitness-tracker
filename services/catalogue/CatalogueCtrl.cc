#include "CatalogueCtrl.h"
#include "../../db/exercises.h"

void CatalogueCtrl::list(const HttpRequestPtr &req, Callback &&cb)
{
    Exercise ex[100];
    int n = exercise_list(ex, 100);

    //loops through all exercises 
    //and then converts them into json objects and add them to array
    Json::Value arr(Json::arrayValue);
    for (int i = 0; i < n; i++) {
        Json::Value o;
        o["id"] = ex[i].id;
        o["name"] = ex[i].name;
        o["muscle_group"] = ex[i].muscle_group;
        o["description"] = ex[i].description;
        arr.append(o);
    }
    cb(HttpResponse::newHttpJsonResponse(arr));
}

void CatalogueCtrl::health(const HttpRequestPtr &req, Callback &&cb)
{
    Json::Value o;
    o["status"] = "ok";
    cb(HttpResponse::newHttpJsonResponse(o));
}
