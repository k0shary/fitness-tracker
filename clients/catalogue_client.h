#ifndef CATALOGUE_CLIENT_H
#define CATALOGUE_CLIENT_H

#include <drogon/drogon.h>
#include <drogon/utils/coroutine.h>
#include <vector>
#include "../db/exercises.h"

drogon::Task<int> catalogue_list(std::vector<Exercise> &out);


#endif
