#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "${SCRIPT_DIR}")"
ENV_FILE="${ROOT_DIR}/.env"

trap 'echo "[status] ERROR on line ${LINENO}" >&2' ERR

if [[ ! -f "${ENV_FILE}" ]]; then
    ENV_FILE="${ROOT_DIR}/.env.example"
fi

# shellcheck source=/dev/null
source "${ENV_FILE}"

echo "== Containers =="
docker ps -a \
    --filter "name=^${DB_CONTAINER}$" \
    --filter "name=^${APP_CONTAINER}$" \
    --format 'table {{.Names}}\t{{.Status}}\t{{.Image}}'

echo
echo "== Network =="
if docker network inspect "${NETWORK_NAME}" >/dev/null 2>&1; then
    echo "${NETWORK_NAME}: exists"
else
    echo "${NETWORK_NAME}: not found"
fi

echo
echo "== Volume =="
if docker volume inspect "${VOLUME_NAME}" >/dev/null 2>&1; then
    echo "${VOLUME_NAME}: exists"
else
    echo "${VOLUME_NAME}: not found"
fi

echo
echo "== Database =="
if [[ -n "$(docker ps -q -f "name=^${DB_CONTAINER}$")" ]]; then
    docker exec "${DB_CONTAINER}" pg_isready -U "${POSTGRES_USER}" -d "${POSTGRES_DB}" || true
else
    echo "${DB_CONTAINER}: not running"
fi
