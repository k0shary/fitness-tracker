#build stage
FROM ubuntu:24.04 AS build

ARG DROGON_VERSION=v1.9.11
ARG SERVICE=fitness-web

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake git ca-certificates \
    libjsoncpp-dev uuid-dev zlib1g-dev libssl-dev \
    libsodium-dev libsqlite3-dev \
    && rm -rf /var/lib/apt/lists/*

# Build Drogon from source
RUN git clone --depth 1 --branch ${DROGON_VERSION} \
    --recurse-submodules --shallow-submodules \
    https://github.com/drogonframework/drogon.git /tmp/drogon \
    && cmake -S /tmp/drogon -B /tmp/drogon/build \
        -DCMAKE_BUILD_TYPE=Release -DBUILD_EXAMPLES=OFF \
    && cmake --build /tmp/drogon/build -j"$(nproc)" \
    && cmake --install /tmp/drogon/build \
    && rm -rf /tmp/drogon

# Build application
WORKDIR /src

COPY . .

RUN cmake -S . -B /tmp/build \
    -DCMAKE_BUILD_TYPE=Release \
    -DUI_DIR_PATH=/app/ui \
    && cmake --build /tmp/build \
        --target ${SERVICE} -j"$(nproc)"

#runtime stage
FROM ubuntu:24.04

ARG SERVICE=fitness-web

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    libjsoncpp25 libssl3t64 libsodium23 \
    libsqlite3-0 zlib1g libuuid1 curl \
    && rm -rf /var/lib/apt/lists/* \
    && useradd --system --create-home app \
    && mkdir -p /app /data \
    && chown app:app /app /data

WORKDIR /app

COPY --from=build /tmp/build/${SERVICE} /app/service
COPY ui /app/ui

ENV DB_PATH=/data/fitness.db

USER app

CMD ["/app/service"]
