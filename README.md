# Fitness Tracker (Task 2: microservices)

A server rendered web app for logging strength workouts and tracking progress.
This is the microservices evolution of the Task 1 monolith (tag `task1`).
Built with C++ (Drogon), SQLite, plain HTML/CSS and no client side JavaScript.
DM585 Distributed Web Application Project.

## Run

Requires Docker and Docker Compose.

```bash
docker compose up --build
```

Open http://localhost:8080 and register an account. The first build takes
several minutes because Drogon is compiled from source; later builds are cached.
No manual configuration is needed: all addresses and database paths are set in
`docker-compose.yml`.

Stop with `docker compose down`. Data lives in named volumes and survives
restarts; `docker compose down -v` deletes it. If you reset one service's
volume, reset all of them (`down -v`), otherwise user ids can be reused and
a new user will see another user's old workouts.

## Architecture

```
Browser --> web (8080, public)
              |-- HTTP/JSON --> auth       (8082)  auth.db
              |-- HTTP/JSON --> catalogue  (8081)  catalogue.db
              '-- HTTP/JSON --> tracking   (8083)  tracking.db
```

Only `web` publishes a port. The other three are reachable only on the
internal compose network.

| Service | Port | Owns | Responsibility |
|---|---|---|---|
| `web` (gateway) | 8080 | sessions only, no database | Renders pages, handles forms, keeps the login session, calls the other services |
| `auth` | 8082 | `users` | Registration, Argon2 password hashing, credential checks |
| `catalogue` | 8081 | `exercises` | The exercise list (seeded on first start) |
| `tracking` | 8083 | `workouts`, `workout_sets` | Logging, history, deleting, statistics |

Each service has its own `main.cc`, its own SQLite file in its own volume, and
its own container. They are built from one Dockerfile with a `SERVICE` build
argument, and can be built, started, stopped and redeployed independently
(`web` waits for the others to be healthy at start-up, but keeps running if one
stops later).

## Service APIs (JSON over HTTP)

### auth (8082)
| Method | Path | Body | Reply |
|---|---|---|---|
| POST | `/register` | `username`, `email`, `password` | 201, 400 (invalid), 409 (already registered) |
| POST | `/verify` | `email`, `password` | 200 `{id, username}`, 401 |
| GET | `/health` | | 200 |

### catalogue (8081)
| Method | Path | Reply |
|---|---|---|
| GET | `/exercises` | 200, array of `{id, name, muscle_group, description}` |
| GET | `/health` | 200 |

### tracking (8083)
| Method | Path | Parameters / body | Reply |
|---|---|---|---|
| POST | `/sets` | `user_id, date, exercise_id, exercise_name, sets, reps, weight` | 201, 400 |
| GET | `/sets` | `user_id`, `limit` | grouped history |
| POST | `/sets/delete` | `user_id, date, exercise_id, reps, weight` | 200 |
| GET | `/stats` | `user_id` | totals, workouts this week, last date |
| GET | `/stats/bests` | `user_id` | best weight per exercise |
| GET | `/stats/weekly` | `user_id`, `limit` | volume per week |
| GET | `/stats/trend` | `user_id`, `exercise_id` | best weight per week for one exercise |
| GET | `/health` | | 200 |

## Data ownership and consistency

- No shared database and no cross-service joins. `user_id` and `exercise_id`
  are plain integers in `tracking`.
- `tracking` stores the exercise name with each set (denormalised), so history
  and statistics do not depend on the catalogue being up. Renamed exercises
  keep their old name in old sets.
- The gateway resolves the exercise name from `catalogue` when a set is logged.

## Failure behaviour

All calls from the gateway have a 3 second timeout. When a service is down:

| Service down | Effect |
|---|---|
| `tracking` | Dashboard, workouts and progress load with a notice; logging and login still work |
| `catalogue` | `/exercises` returns 503; workouts and progress show a notice |
| `auth` | New logins and registrations show "temporarily unavailable"; existing sessions keep working |

Services recover without restarting `web`.

## Repository layout

| Path                                                          | Purpose                                                                                                                                 |
|---------------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------|
| `main.cc`, `controllers/`, `filters/`, `views/`, `ui/`        | Web gateway                                                                                                                             |
| `clients/`                                                    | HTTP clients the gateway uses to call the services                                                                                      |
| `services/auth/`, `services/catalogue/`, `services/tracking/` | One folder per service (`main.cc` plus its API controller)                                                                              |
| `db/`                                                         | SQLite modules per domain, shared as source; each service compiles only the ones it needs. The gateway uses only the data class headers |
| `Dockerfile`, `docker-compose.yml`                            | Single Dockerfile (`SERVICE` build arg) and the compose file                                                                            |

## Limitations

- Services trust the `user_id` sent by the gateway; there is no service to service authentication.
- Traffic between containers is plain HTTP, including passwords sent to `auth`. TLS would be needed outside a private network.
- Logging several sets in one request is not transactional.
- No CSRF tokens, rate limiting or HTTPS.
- Data from Task 1 is not migrated.
