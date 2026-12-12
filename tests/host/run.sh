#!/bin/sh
set -eu
binary=$(mktemp)
trap 'rm -f "$binary"' EXIT
"${CXX:-c++}" -std=c++17 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
  -DESP8266 -Itests/host -Isrc tests/host/test_transport.cpp src/AsyncMqttClient.cpp \
  src/AsyncMqttClient/Packets/*.cpp -o "$binary"
for scenario in acks disconnect keepalive ping rollover fragments; do
  "$binary" "$scenario"
done
