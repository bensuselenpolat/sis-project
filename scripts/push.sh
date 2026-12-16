#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
IMAGE_NAME="sis-project-app"
DOCKER_USER="bensuselenpolat"
TAG="${1:-latest}"
REMOTE_IMAGE="$DOCKER_USER/$IMAGE_NAME:$TAG"

echo "Preparing Docker image for publication..."

# Check Docker access
if ! docker info >/dev/null 2>&1; then
    echo "Error: Docker is not available." >&2
    exit 1
fi

# Build application image
echo "Building application image..."
docker build -t "$IMAGE_NAME:$TAG" "$PROJECT_DIR"

# Tag image for Docker Hub
echo "Tagging image..."
docker tag "$IMAGE_NAME:$TAG" "$REMOTE_IMAGE"

# Push image to Docker Hub
echo "Pushing image to Docker Hub..."
docker push "$REMOTE_IMAGE"

echo "Image published successfully: $REMOTE_IMAGE"
