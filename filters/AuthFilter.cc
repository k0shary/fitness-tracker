#include "AuthFilter.h"
#include <drogon/HttpResponse.h>

void AuthFilter::doFilter(const drogon::HttpRequestPtr &req,
                          drogon::FilterCallback &&fcb,
                          drogon::FilterChainCallback &&fccb)
{
    if (req->session()->find("user_id"))
        fccb();
    else
        fcb(drogon::HttpResponse::newRedirectionResponse("/login"));
}
