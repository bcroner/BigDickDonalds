# Stage 1: Build C++20 bdd_cli & run unit tests
FROM debian:bookworm-slim AS builder

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src
COPY tests ./tests

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=20 \
    && cmake --build build -j \
    && ctest --test-dir build --output-on-failure

# Stage 2: Minimal production runtime for GrabABot fleet nodes
FROM python:3.12-slim-bookworm

LABEL org.opencontainers.image.source="https://github.com/bcroner/BigDickDonalds"
LABEL org.opencontainers.image.licenses="AGPL-3.0-or-later"

WORKDIR /app
COPY --from=builder /src/build/bdd_cli /usr/local/bin/bdd_cli
COPY robots ./robots
COPY LICENSE README.md ./

RUN mkdir -p /data/bdb && chmod +x /app/robots/graba_bot/bridge.py

ENV BDD_TELEMETRY_DIR=/data/bdb
ENV BDD_CLI_PATH=/usr/local/bin/bdd_cli
ENV GRABABOT_HOST=127.0.0.1
ENV GRABABOT_PORT=5570

ENTRYPOINT ["/usr/local/bin/bdd_cli"]
CMD ["--menu"]
