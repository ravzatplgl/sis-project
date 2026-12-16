#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "${SCRIPT_DIR}")"
ENV_FILE="${ROOT_DIR}/.env"

trap 'echo "[reset] ERROR on line ${LINENO}" >&2' ERR

if [[ ! -f "${ENV_FILE}" ]]; then
    ENV_FILE="${ROOT_DIR}/.env.example"
fi

# shellcheck source=/dev/null
source "${ENV_FILE}"

echo "[reset] Removing containers"
docker rm -f "${APP_CONTAINER}" "${DB_CONTAINER}" >/dev/null 2>&1 || true

echo "[reset] Removing network ${NETWORK_NAME}"
docker network rm "${NETWORK_NAME}" >/dev/null 2>&1 || true

echo "[reset] Removing volume ${VOLUME_NAME}"
docker volume rm "${VOLUME_NAME}" >/dev/null 2>&1 || true

echo "[reset] Done (all data deleted)"
