A server rendered workout tracking website built with C++ (Drogon), SQLite, HTML and CSS.
DM585 Distributed Web Application Project.

## Features
- Register, log in and log out
- Exercise catalogue
- Log sets, grouped history, delete
- Dashboard with totals and recent sets
- Progress page: personal bests and a weekly best chart

## Run with Docker
```bash
docker compose up --build
```
Open http://localhost:8080. The first build takes several minutes because
Drogon is compiled from source. Data is kept in the `dbdata` volume;
`docker compose down -v` deletes it.

## Build locally (optional)
Requires Drogon, libsodium, SQLite3 and CMake.
```bash
cmake -S . -B build && cmake --build build
./build/fitness-web        # run from the project root
```
`DB_PATH` sets the database file (default `fitness.db`)
