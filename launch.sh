#!/usr/bin/env bash
set -e

CONTROL_UNIT_ID="${1:?Usage: $0 <control_unit_id> [device_id]}"
DEVICE_ID="${2:-$1}"
IMAGE="pub_talker"

docker build -t "$IMAGE" "$(dirname "$0")"

docker run -d \
  --network host \
  --name "pub_${CONTROL_UNIT_ID}" \
  -e CONTROL_UNIT_ID="$CONTROL_UNIT_ID" \
  -e DEVICE_ID="$DEVICE_ID" \
  "$IMAGE"

echo "Started container 'pub_${CONTROL_UNIT_ID}' (control_unit_id=$CONTROL_UNIT_ID, device_id=$DEVICE_ID)"
