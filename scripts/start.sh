#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ENV_FILE="$PROJECT_DIR/.env"

NETWORK_NAME="sis-network"
VOLUME_NAME="sis-pgdata"
DB_CONTAINER="sis-postgres"
DB_IMAGE="postgres:latest"

echo "Starting Student Information System..."

# Check environment file
if [[ ! -f "$ENV_FILE" ]]; then
    echo "Error: .env file not found." >&2
    exit 1
fi

# Create Docker network if it does not exist
if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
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
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        --env-file "$ENV_FILE" \
        -v "$VOLUME_NAME:/var/lib/postgresql" \
        "$DB_IMAGE"
fi

# Wait for PostgreSQL to be ready
echo "Waiting for PostgreSQL..."

for ((attempt=1; attempt<=30; attempt++)); do
    if docker exec "$DB_CONTAINER" sh -c 'pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB"' >/dev/null 2>&1; then
        echo "PostgreSQL is ready."
        exit 0
    fi

    sleep 2
done

echo "Error: PostgreSQL did not become ready." >&2
exit 1

# TODO: Build and run the application container.
