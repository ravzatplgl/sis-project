#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(dirname "${SCRIPT_DIR}")"
ENV_FILE="${ROOT_DIR}/.env"

trap 'echo "[push] ERROR on line ${LINENO}" >&2' ERR

if [[ ! -f "${ENV_FILE}" ]]; then
    ENV_FILE="${ROOT_DIR}/.env.example"
fi

# shellcheck source=/dev/null
source "${ENV_FILE}"

TAG="${1:-latest}"
IMAGE="${DOCKERHUB_USER}/${APP_IMAGE}"

echo "[push] Building ${IMAGE}:${TAG}"
docker build -t "${IMAGE}:${TAG}" "${ROOT_DIR}"

if [[ "${TAG}" != "latest" ]]; then
    docker tag "${IMAGE}:${TAG}" "${IMAGE}:latest"
fi

echo "[push] Pushing ${IMAGE}:${TAG}"
docker push "${IMAGE}:${TAG}"

if [[ "${TAG}" != "latest" ]]; then
    echo "[push] Pushing ${IMAGE}:latest"
    docker push "${IMAGE}:latest"
fi

echo "[push] Done: https://hub.docker.com/r/${IMAGE}"
