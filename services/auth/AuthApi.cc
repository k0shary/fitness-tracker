#include "AuthApi.h"
#include "../../db/users.h"
#include <sodium.h>
#include <stdio.h>
#include <string>

static HttpResponsePtr reply(HttpStatusCode code, const Json::Value &v)
{
    HttpResponsePtr r = HttpResponse::newHttpJsonResponse(v);
    r->setStatusCode(code);
    return r;
}

static HttpResponsePtr fail(HttpStatusCode code, const char *msg)
{
    Json::Value v;
    v["error"] = msg;
    return reply(code, v);
}

static std::string field(const Json::Value &j, const char *key)
{
    const Json::Value &v = j[key];
    return v.isString() ? v.asString() : std::string();
}

void AuthApi::registerUser(const HttpRequestPtr &req, Callback &&cb)
{
    std::shared_ptr<Json::Value> j = req->getJsonObject();
    if (!j || !j->isObject()) {
        cb(fail(k400BadRequest, "JSON body required"));
        return;
    }
    std::string username = field(*j, "username");
    std::string email = field(*j, "email");
    std::string pw = field(*j, "password");

    if (username.empty() || username.size() > 40 ||
        email.empty() || email.size() > 100 ||
        pw.size() < 8 || pw.size() > 200) {
        cb(fail(k400BadRequest,
                "Username, email and password (min 8 characters) required."));
        return;
    }

    char hash[crypto_pwhash_STRBYTES];
    if (crypto_pwhash_str(hash, pw.c_str(), pw.size(),
                          crypto_pwhash_OPSLIMIT_INTERACTIVE,
                          crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0) {
        cb(fail(k500InternalServerError, "hashing failed"));
        return;
    }
    if (user_create(username.c_str(), email.c_str(), hash) != 0) {
        cb(fail(k409Conflict, "Username or email already registered."));
        return;
    }
    Json::Value ok;
    ok["status"] = "created";
    cb(reply(k201Created, ok));
}

void AuthApi::verify(const HttpRequestPtr &req, Callback &&cb)
{
    std::shared_ptr<Json::Value> j = req->getJsonObject();
    if (!j || !j->isObject()) {
        cb(fail(k400BadRequest, "JSON body required"));
        return;
    }
    std::string email = field(*j, "email");
    std::string pw = field(*j, "password");
    char hash[crypto_pwhash_STRBYTES];
    char username[64];
    int id;

    if (!user_find(email.c_str(), &id, hash, sizeof(hash)) ||
        crypto_pwhash_str_verify(hash, pw.c_str(), pw.size()) != 0) {
        cb(fail(k401Unauthorized, "invalid credentials"));
        return;
    }
    user_username(id, username, sizeof(username));
    Json::Value o;
    o["id"] = id;
    o["username"] = username;
    cb(reply(k200OK, o));
}

void AuthApi::health(const HttpRequestPtr &req, Callback &&cb)
{
    Json::Value o;
    o["status"] = "ok";
    cb(reply(k200OK, o));
}
