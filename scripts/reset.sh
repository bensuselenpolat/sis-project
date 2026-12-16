#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VOLUME_NAME="sis-pgdata"

echo "Student Information System Reset"

# Check Docker access
if ! docker info >/dev/null 2>&1; then
    echo "Error: Docker is not available." >&2
    exit 1
fi

# Check environment configuration
if [[ ! -f "$PROJECT_DIR/.env" ]]; then
    echo "Error: .env file not found." >&2
    exit 1
fi

# Request explicit confirmation
echo "WARNING: All stored student records will be permanently deleted."
if ! read -r -p "Type RESET to continue: " confirmation; then
    echo "Reset cancelled."
    exit 0
fi

if [[ "$confirmation" != "RESET" ]]; then
    echo "Reset cancelled."
    exit 0
fi

# Stop containers and remove network
bash "$PROJECT_DIR/scripts/stop.sh"

# Remove persistent database volume
if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
    docker volume rm "$VOLUME_NAME"
fi

echo "Reset complete. System stopped. Run scripts/start.sh to start again."
