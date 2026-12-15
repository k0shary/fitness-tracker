#ifndef AUTH_CLIENT_H
#define AUTH_CLIENT_H

#include <drogon/drogon.h>
#include <drogon/utils/coroutine.h>
#include <string>

drogon::Task<int> auth_verify(std::string email, std::string password,
                              int &id, std::string &username);
drogon::Task<int> auth_register(std::string username, std::string email,
                                std::string password, std::string &error);

#endif
