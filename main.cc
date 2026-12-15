#include <drogon/drogon.h>

int main(void)
{
    drogon::app()
        .addListener("0.0.0.0", 8080)
        .setDocumentRoot(UI_DIR)
        .enableSession(7200)
        .run();
    return 0;
}
