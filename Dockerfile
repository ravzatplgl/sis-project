FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake libpqxx-dev libpq-dev postgresql-client \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt ./
COPY include/ include/
COPY src/ src/

RUN cmake -S . -B build && cmake --build build \
    && cp build/sis /usr/local/bin/sis

ENTRYPOINT ["sis"]
