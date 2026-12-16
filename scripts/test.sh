#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "${SCRIPT_DIR}")"
ENV_FILE="${ROOT_DIR}/.env"

trap 'echo "[test] ERROR on line ${LINENO}" >&2' ERR

if [[ ! -f "${ENV_FILE}" ]]; then
    ENV_FILE="${ROOT_DIR}/.env.example"
fi

# shellcheck source=/dev/null
source "${ENV_FILE}"

echo "[test] Building image ${APP_IMAGE}:dev"
docker build -q -t "${APP_IMAGE}:dev" "${ROOT_DIR}" >/dev/null

if [[ -z "$(docker ps -q -f "name=^${DB_CONTAINER}$")" ]]; then
    echo "[test] Database is not running, starting it"
    "${SCRIPT_DIR}/start.sh" >/dev/null
fi

echo "[test] Running tests"
docker run --rm \
    --network "${NETWORK_NAME}" \
    --env-file "${ENV_FILE}" \
    --entrypoint /app/build/sis_tests \
    "${APP_IMAGE}:dev"
