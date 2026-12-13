#ifndef SERVICE_H
#define SERVICE_H

#include <drogon/drogon.h>
#include <drogon/utils/coroutine.h>
#include <map>
#include <string>

class ServiceReply {
public:
    int status;   
    Json::Value json;
};

std::string service_url(const char *env_name, const char *fallback);

drogon::Task<ServiceReply> service_get(std::string base, std::string path,
                                       std::map<std::string, std::string> query);
drogon::Task<ServiceReply> service_post(std::string base, std::string path,
                                        Json::Value body);

#endif
