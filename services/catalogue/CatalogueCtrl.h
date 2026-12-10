#ifndef CATALOGUECTRL_H
#define CATALOGUECTRL_H

#include <drogon/HttpController.h>
#include <functional>
using namespace drogon;

typedef std::function<void(const HttpResponsePtr &)> Callback;

class CatalogueCtrl : public HttpController<CatalogueCtrl>
{
public:
    void list(const HttpRequestPtr &req, Callback &&cb);
    void health(const HttpRequestPtr &req, Callback &&cb);

    METHOD_LIST_BEGIN
    ADD_METHOD_TO(CatalogueCtrl::list,   "/exercises", Get);
    ADD_METHOD_TO(CatalogueCtrl::health, "/health",    Get);
    METHOD_LIST_END
};

#endif
