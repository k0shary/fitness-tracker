#ifndef TRACKINGAPI_H
#define TRACKINGAPI_H

#include <drogon/HttpController.h>
#include <functional>
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class TrackingApi : public HttpController<TrackingApi>
{
public:
    void addSets(const HttpRequestPtr &req, Callback &&cb);
    void listSets(const HttpRequestPtr &req, Callback &&cb);
    void deleteSets(const HttpRequestPtr &req, Callback &&cb);
    void stats(const HttpRequestPtr &req, Callback &&cb);
    void bests(const HttpRequestPtr &req, Callback &&cb);
    void weekly(const HttpRequestPtr &req, Callback &&cb);
    void trend(const HttpRequestPtr &req, Callback &&cb);
    void health(const HttpRequestPtr &req, Callback &&cb);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(TrackingApi::addSets,    "/sets",         Post);
    ADD_METHOD_TO(TrackingApi::listSets,   "/sets",         Get);
    ADD_METHOD_TO(TrackingApi::deleteSets, "/sets/delete",  Post);
    ADD_METHOD_TO(TrackingApi::stats,      "/stats",        Get);
    ADD_METHOD_TO(TrackingApi::bests,      "/stats/bests",  Get);
    ADD_METHOD_TO(TrackingApi::weekly,     "/stats/weekly", Get);
    ADD_METHOD_TO(TrackingApi::trend,      "/stats/trend",  Get);
    ADD_METHOD_TO(TrackingApi::health,     "/health",       Get);
    METHOD_LIST_END
};

#endif
