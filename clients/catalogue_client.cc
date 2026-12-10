#include "catalogue_client.h"
#include <stdio.h>
#include <stdlib.h>
using namespace drogon;

Task<int> catalogue_list(std::vector<Exercise> &out)
{
    const char *env = getenv("CATALOGUE_URL");
    std::string url = env ? env : "http://localhost:8081";

    auto client = HttpClient::newHttpClient(url);
    auto req = HttpRequest::newHttpRequest();
    req->setPath("/exercises");
    try {
        auto resp = co_await client->sendRequestCoro(req, 3.0);   /// 3 s timeout
        if (resp->statusCode() != k200OK)
            co_return -1;
        auto json = resp->getJsonObject();
        if (!json || !json->isArray())
            co_return -1;
        for (const auto &e : *json) {
            Exercise x;
            x.id = e["id"].asInt();
            snprintf(x.name, sizeof(x.name), "%s", e["name"].asCString());
            snprintf(x.muscle_group, sizeof(x.muscle_group), "%s", e["muscle_group"].asCString());
            snprintf(x.description, sizeof(x.description), "%s", e["description"].asCString());
            out.push_back(x);
        }
    } catch (...) {
        co_return -1;
    }
    co_return 0;
}
