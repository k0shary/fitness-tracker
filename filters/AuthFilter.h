#ifndef AUTHFILTER_H
#define AUTHFILTER_H

#include <drogon/HttpFilter.h>
#include <drogon/HttpResponse.h>
#include <drogon/drogon_callbacks.h>

class AuthFilter:
    public drogon::HttpFilter<AuthFilter>
{
    public:
        virtual void doFilter(const drogon::HttpRequestPtr &req,
                          drogon::FilterCallback &&fcb,
                          drogon::FilterChainCallback &&fccb) = 0;
        {
            if (reg->session()->find("user_id"))
                fccb();
            else
                fcb(drogon::HttpResponse::newRedirectionResponse("/login"));
        }
};
#endif
