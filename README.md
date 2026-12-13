# Async MQTT client compatibility fork for ESP8266 and ESP32

[![Build Status](https://github.com/labodj/async-mqtt-client/actions/workflows/push.yml/badge.svg)](https://github.com/labodj/async-mqtt-client/actions/workflows/push.yml)

Use this fork for projects that depend on the older `AsyncMqttClient` API.
Current [Homie firmware](https://github.com/labodj/homie-esp8266) installs
[`espMqttClient`](https://github.com/bertmelis/espMqttClient) automatically.

This repository is the LSH compatibility fork of
[AsyncMqttClient](https://github.com/marvinroger/async-mqtt-client). Its
lineage is `marvinroger` -> `OttoWinter` -> `HeMan` -> `labodj`; the
`-esphome` package name is inherited from the OttoWinter fork. This project is
not maintained by or for the ESPHome project.

## Why this fork exists

The HeMan release used by older Homie versions pins the discontinued `esphome` async TCP
packages and does not compile with current ESP32 Arduino 3 toolchains. This
fork keeps that MQTT implementation and public API while switching its network
dependencies to the maintained
[ESP32Async](https://github.com/ESP32Async) packages:

- `ESP32Async/ESPAsyncTCP ^2.0.0` on ESP8266
- `ESP32Async/AsyncTCP ^3.5.0` on ESP32 and LibreTiny

It also handles the current ESP32 `AsyncClient::close()` API without changing
the immediate-close behavior required by the ESP8266 backend. When TCP buffers fill, queued acknowledgements keep their arrival order
and a requested clean disconnect is retried when space becomes available.
Setting the MQTT keepalive to zero disables automatic pings and idle timeouts.

## Features

- MQTT 3.1.1
- Fully asynchronous operation
- Subscribe and publish at QoS 0, 1 and 2
- ESP8266, ESP32 Arduino 2, and pioarduino stable CI builds

The current ESP32Async transports do not provide the historical asynchronous
SSL/TLS path. See [limitations and known issues](docs/4.-Limitations-and-known-issues.md).

## Installation

Install the tagged release with PlatformIO:

```ini
lib_deps =
  https://github.com/labodj/async-mqtt-client.git#v2.1.7
```

PlatformIO reads the tagged library manifest and installs the transport for your board.

For a first build from this checkout, install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/)
and run the ESP8266 example from the repository root:

```bash
platformio ci --lib=. --board esp12e -O "lib_compat_mode=strict" examples/FullyFeatured-ESP8266
```

Look for `SUCCESS` in the build output. The [getting started guide](docs/1.-Getting-started.md)
also links to the ESP32 sketch and the API reference.
