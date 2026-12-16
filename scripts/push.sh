#!/usr/bin/env bash

set -euo pipefail

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
IMAGE_NAME="sis-project-app"
DOCKER_USER="bensuselenpolat"
if [[ $# -ne 1 || ! ${1:-} =~ ^[a-zA-Z0-9_][a-zA-Z0-9_.-]{0,127}$ ]]; then
    echo "Usage: $0 TAG (example: test-v1.0)" >&2
    exit 2
fi
TAG="$1"
if [[ "$TAG" == v1.0 ]]; then
    echo "Refusing to overwrite the published v1.0 release." >&2
    exit 2
fi
REMOTE_IMAGE="$DOCKER_USER/$IMAGE_NAME:$TAG"

echo "Preparing Docker image for publication..."

# Check Docker access
if ! docker info >/dev/null 2>&1; then
    echo "Error: Docker is not available." >&2
    exit 1
fi

# Never fall back to a single platform for release tags.
if [[ "$TAG" == latest || "$TAG" == v[0-9]* ]]; then
    docker buildx build --platform linux/amd64,linux/arm64 \
        --tag "$REMOTE_IMAGE" --push "$PROJECT_DIR"
    echo "Multi-platform image published: $REMOTE_IMAGE"
    exit 0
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
