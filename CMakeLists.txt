cmake_minimum_required(VERSION 3.5...3.28)
project(fitness-web CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Drogon CONFIG REQUIRED)

##web gateway No database code
aux_source_directory(controllers CTL_SRC)
aux_source_directory(filters FILTER_SRC)
aux_source_directory(clients CLIENT_SRC)

add_executable(${PROJECT_NAME} main.cc ${CTL_SRC} ${FILTER_SRC} ${CLIENT_SRC})
target_link_libraries(${PROJECT_NAME} PRIVATE Drogon::Drogon)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
drogon_create_views(${PROJECT_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/views
                    ${CMAKE_CURRENT_BINARY_DIR})

set(UI_DIR_PATH "${CMAKE_SOURCE_DIR}/ui" CACHE PATH
    "Directory served as document root")
target_compile_definitions(${PROJECT_NAME} PRIVATE UI_DIR="${UI_DIR_PATH}")

###catalogue service (owns exercises)
add_executable(catalogue
    services/catalogue/main.cc
    services/catalogue/CatalogueCtrl.cc
    db/db.cc db/exercises.cc)
target_link_libraries(catalogue PRIVATE Drogon::Drogon sqlite3)

###tracking service (owns workouts, workout_sets)
add_executable(tracking
    services/tracking/main.cc
    services/tracking/TrackingApi.cc
    db/db.cc db/workouts.cc db/stats.cc)
target_link_libraries(tracking PRIVATE Drogon::Drogon sqlite3)

###auth service
add_executable(auth
    services/auth/main.cc
    services/auth/AuthApi.cc
    db/db.cc db/users.cc)
target_link_libraries(auth PRIVATE Drogon::Drogon sodium sqlite3)
