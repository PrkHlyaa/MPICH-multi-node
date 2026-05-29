#!/bin/bash
# Helper: build and run the MPI multi-node demo
set -e

echo "Building and starting containers..."
docker-compose up --build -d

echo "Waiting a few seconds for SSH services to come up..."
sleep 6

echo "Running mpiexec from launcher3 and launcher5 (output will appear in their logs)..."
# launcher3 runs the 3-node demo; launcher5 runs the 5-node demo (see docker-compose)

echo "To follow 3-node output, run: docker logs -f launcher3"
echo "To follow 5-node output, run: docker logs -f launcher5"

# optional: show logs
# docker logs -f launcher3
# docker logs -f launcher5
