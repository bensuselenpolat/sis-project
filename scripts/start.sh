#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ENV_FILE="$PROJECT_DIR/.env"

NETWORK_NAME="sis-network"
VOLUME_NAME="sis-pgdata"
DB_CONTAINER="sis-postgres"
DB_IMAGE="postgres:latest"
APP_CONTAINER="sis-app"
APP_IMAGE="sis-project-app:latest"

NETWORK_CREATED=false
DB_CREATED=false
APP_CREATED=false

# Cleanup on failure
cleanup() {
    local exit_code=$?

    if [[ "$exit_code" -ne 0 ]]; then
        echo "Error: System startup failed." >&2
        echo "Cleaning up new resources..." >&2

        if [[ "$APP_CREATED" == true ]]; then
            docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
        fi

        if [[ "$DB_CREATED" == true ]]; then
            docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
        fi

        if [[ "$NETWORK_CREATED" == true ]]; then
            docker network rm "$NETWORK_NAME" >/dev/null 2>&1 || true
        fi

        echo "Database volume preserved."
    fi

    return "$exit_code"
}

trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

echo "Starting Student Information System..."

# Check Docker access
if ! docker info >/dev/null 2>&1; then
    echo "Error: Docker is not available." >&2
    exit 1
fi

# Check environment file
if [[ ! -f "$ENV_FILE" ]]; then
    echo "Error: .env file not found." >&2
    exit 1
fi

# Create Docker network if it does not exist
if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    NETWORK_CREATED=true
    docker network create --driver bridge "$NETWORK_NAME"
fi

# Create persistent volume if it does not exist
if ! docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    docker volume create "$VOLUME_NAME"
fi

# Start or create PostgreSQL container
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker start "$DB_CONTAINER" >/dev/null
else
    DB_CREATED=true

    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        --env-file "$ENV_FILE" \
        -v "$VOLUME_NAME:/var/lib/postgresql" \
        "$DB_IMAGE"
fi

# Wait for PostgreSQL to be ready
echo "Waiting for PostgreSQL..."

DB_READY=false

for ((attempt=1; attempt<=30; attempt++)); do
    if docker exec "$DB_CONTAINER" sh -c 'pg_isready -h localhost -U "$POSTGRES_USER" -d "$POSTGRES_DB"' >/dev/null 2>&1; then
        echo "PostgreSQL is ready."
        DB_READY=true
        break
    fi

    sleep 2
done

if [[ "$DB_READY" != true ]]; then
    echo "Error: PostgreSQL did not become ready." >&2
    exit 1
fi

# Build application image
echo "Building application image..."
docker build -t "$APP_IMAGE" "$PROJECT_DIR"

# Remove old application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker stop "$APP_CONTAINER" >/dev/null
    docker rm "$APP_CONTAINER" >/dev/null
fi

# Start application container
echo "Starting application container..."

APP_CREATED=true

docker run -d \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    --env-file "$ENV_FILE" \
    -e DB_HOST="$DB_CONTAINER" \
    -e DB_PORT=5432 \
    --entrypoint sleep \
    "$APP_IMAGE" infinity

# Run application
docker exec "$APP_CONTAINER" /app/build/sis

echo "Student Information System started successfully."
