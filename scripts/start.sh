#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "${SCRIPT_DIR}")"
ENV_FILE="${ROOT_DIR}/.env"

trap 'echo "[start] ERROR on line ${LINENO}" >&2' ERR

if [[ ! -f "${ENV_FILE}" ]]; then
    echo "[start] .env not found, copying .env.example"
    cp "${ROOT_DIR}/.env.example" "${ENV_FILE}"
fi

# shellcheck source=/dev/null
source "${ENV_FILE}"

POSTGRES_IMAGE="${POSTGRES_IMAGE:-postgres:16}"

echo "[start] Ensuring network ${NETWORK_NAME}"
docker network inspect "${NETWORK_NAME}" >/dev/null 2>&1 \
    || docker network create "${NETWORK_NAME}" >/dev/null

echo "[start] Ensuring volume ${VOLUME_NAME}"
docker volume inspect "${VOLUME_NAME}" >/dev/null 2>&1 \
    || docker volume create "${VOLUME_NAME}" >/dev/null

if [[ "$(docker ps -q -f name="^${DB_CONTAINER}$")" ]]; then
    echo "[start] Database container already running"
elif [[ "$(docker ps -aq -f name="^${DB_CONTAINER}$")" ]]; then
    echo "[start] Starting existing database container"
    docker start "${DB_CONTAINER}" >/dev/null
else
    echo "[start] Creating database container"
    docker run -d --name "${DB_CONTAINER}" \
        --network "${NETWORK_NAME}" \
        -v "${VOLUME_NAME}:/var/lib/postgresql/data" \
        -e POSTGRES_USER="${POSTGRES_USER}" \
        -e POSTGRES_PASSWORD="${POSTGRES_PASSWORD}" \
        -e POSTGRES_DB="${POSTGRES_DB}" \
        "${POSTGRES_IMAGE}" >/dev/null
fi

echo "[start] Waiting for database to be ready"
for _ in $(seq 1 30); do
    if docker exec "${DB_CONTAINER}" pg_isready -U "${POSTGRES_USER}" -d "${POSTGRES_DB}" >/dev/null 2>&1; then
        echo "[start] Database is ready"
        break
    fi
    sleep 2
done
docker exec "${DB_CONTAINER}" pg_isready -U "${POSTGRES_USER}" -d "${POSTGRES_DB}"

echo "[start] Building application image ${APP_IMAGE}:dev"
docker build -t "${APP_IMAGE}:dev" "${ROOT_DIR}"

echo "[start] Running application container"
docker rm -f "${APP_CONTAINER}" >/dev/null 2>&1 || true
docker run --rm --name "${APP_CONTAINER}" \
    --network "${NETWORK_NAME}" \
    --env-file "${ENV_FILE}" \
    "${APP_IMAGE}:dev" list
