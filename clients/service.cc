#include "service.h"
#include <stdlib.h>
using namespace drogon;

std::string service_url(const char *env_name, const char *fallback)
{
    const char *v = getenv(env_name);
    return v ? v : fallback;
}

Task<ServiceReply> service_get(std::string base, std::string path,
                               std::map<std::string, std::string> query)
{
    ServiceReply r;
    r.status = 0;
    try {
        HttpClientPtr client = HttpClient::newHttpClient(base);
        HttpRequestPtr req = HttpRequest::newHttpRequest();
        req->setPath(path);
        for (std::map<std::string, std::string>::const_iterator it = query.begin();
             it != query.end(); ++it)
            req->setParameter(it->first, it->second);
        HttpResponsePtr resp = co_await client->sendRequestCoro(req, 3.0);
        r.status = (int)resp->statusCode();
        std::shared_ptr<Json::Value> j = resp->getJsonObject();
        if (j)
            r.json = *j;
    } catch (...) {
        r.status = 0;
    }
    co_return r;
}

Task<ServiceReply> service_post(std::string base, std::string path, Json::Value body)
{
    ServiceReply r;
    r.status = 0;
    try {
        HttpClientPtr client = HttpClient::newHttpClient(base);
        HttpRequestPtr req = HttpRequest::newHttpJsonRequest(body);
        req->setPath(path);
        req->setMethod(Post);
        HttpResponsePtr resp = co_await client->sendRequestCoro(req, 3.0);
        r.status = (int)resp->statusCode();
        std::shared_ptr<Json::Value> j = resp->getJsonObject();
        if (j)
            r.json = *j;
    } catch (...) {
        r.status = 0;
    }
    co_return r;
}
