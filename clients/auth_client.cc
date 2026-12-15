#include "auth_client.h"
#include "service.h"
using namespace drogon;

static std::string base(void)
{
    return service_url("AUTH_URL", "http://localhost:8082");
}

Task<int> auth_verify(std::string email, std::string password,
                      int &id, std::string &username)
{
    Json::Value b;
    b["email"] = email;
    b["password"] = password;
    ServiceReply r = co_await service_post(base(), "/verify", b);
    if (r.status == 401)
        co_return 1;
    if (r.status != 200)
        co_return -1;
    id = r.json["id"].asInt();
    username = r.json["username"].asString();
    co_return 0;
}

Task<int> auth_register(std::string username, std::string email,
                        std::string password, std::string &error)
{
    Json::Value b;
    b["username"] = username;
    b["email"] = email;
    b["password"] = password;
    ServiceReply r = co_await service_post(base(), "/register", b);
    if (r.status == 201)
        co_return 0;
    if (r.status == 400 || r.status == 409) {
        error = r.json["error"].asString();
        co_return 1;
    }
    co_return -1;
}
