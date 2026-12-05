#!/usr/bin/env bash

set -euo pipefail

APP_CONTAINER="sis-app"
DB_CONTAINER="sis-postgres"
NETWORK_NAME="sis-network"

echo "Stopping Student Information System..."

# Stop and remove application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker stop "$APP_CONTAINER"
    docker rm "$APP_CONTAINER"
fi

# Stop and remove PostgreSQL container
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker stop "$DB_CONTAINER"
    docker rm "$DB_CONTAINER"
fi

# Remove Docker network
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network rm "$NETWORK_NAME"
fi

# Preserve database volume
echo "Database volume preserved."
echo "Student Information System stopped successfully."
