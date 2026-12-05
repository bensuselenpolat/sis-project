#!/usr/bin/env bash

set -euo pipefail

APP_CONTAINER="sis-app"
DB_CONTAINER="sis-postgres"
NETWORK_NAME="sis-network"
VOLUME_NAME="sis-pgdata"

echo "Student Information System Status"
echo "---------------------------------"

# Check application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    echo "Application: $(docker inspect --format '{{.State.Status}}' "$APP_CONTAINER")"
else
    echo "Application: Not created"
fi

# Check PostgreSQL container
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    echo "PostgreSQL: $(docker inspect --format '{{.State.Status}}' "$DB_CONTAINER")"

    if docker exec "$DB_CONTAINER" sh -c 'pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB"' >/dev/null 2>&1; then
        echo "Database connection: Ready"
    else
        echo "Database connection: Not ready"
    fi
else
    echo "PostgreSQL: Not created"
    echo "Database connection: Not available"
fi

# Check Docker network
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    echo "Network: Available"
else
    echo "Network: Not created"
fi

# Check persistent volume
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    echo "Volume: Available"
else
    echo "Volume: Not created"
fi

echo "---------------------------------"
