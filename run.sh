#!/bin/bash
# Helper: build and run the MPI multi-node demo
set -e

echo "Building and starting containers..."
docker-compose up --build -d

echo "Waiting a few seconds for SSH services to come up..."
sleep 6

echo "Running mpiexec from launcher (output will appear in launcher logs)..."
# launcher service already runs mpiexec by default (see docker-compose)

echo "To follow output, run: docker logs -f launcher"

# optional: show logs
# docker logs -f launcher
