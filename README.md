<h1 align="center">Async MQTT Client for ESP8266 and ESP32</h1>

<p align="center">
  <a href="https://github.com/labodj/async-mqtt-client/actions/workflows/push.yml">
    <img alt="CI" src="https://github.com/labodj/async-mqtt-client/actions/workflows/push.yml/badge.svg">
  </a>
</p>

**Send sensor readings and receive commands while your Arduino sketch keeps
running.** This MQTT client calls your code when a message arrives or the
connection changes.

Use the [`AsyncMqttClient` API](https://github.com/marvinroger/async-mqtt-client)
in standalone ESP8266 and ESP32 sketches.
[Homie firmware](https://github.com/labodj/homie-esp8266) installs
[`espMqttClient`](https://github.com/bertmelis/espMqttClient) automatically.

**[Build the example](#installation)** ·
[Read the API guide](docs/1.-Getting-started.md) ·
[Check the limitations](docs/4.-Limitations-and-known-issues.md)

## Why this fork exists

The project builds on work by marvinroger, OttoWinter and HeMan. The
`-esphome` package name comes from the OttoWinter fork. This fork is maintained
independently of ESPHome.

This fork uses the maintained [ESP32Async](https://github.com/ESP32Async)
transports, including support for ESP32 Arduino 3.

- `ESP32Async/ESPAsyncTCP ^2.0.0` on ESP8266
- `ESP32Async/AsyncTCP ^3.5.0` on ESP32 and LibreTiny

The client uses the current ESP32 `AsyncClient::close()` API and preserves
the immediate close required on ESP8266. When TCP buffers fill, queued
acknowledgements keep their arrival order. The client retries a requested
clean disconnect when space becomes available.
Setting the MQTT keepalive to zero disables automatic pings and idle timeouts.

## Features

- MQTT 3.1.1
- Fully asynchronous operation
- Subscribe and publish at QoS 0, 1 and 2
- ESP8266, ESP32 Arduino 2, and pioarduino stable CI builds

MQTT over TLS is unavailable with these transports. See [limitations and known issues](docs/4.-Limitations-and-known-issues.md).

## Installation

Add this dependency to your PlatformIO project's `platformio.ini`.

```ini
lib_deps =
  https://github.com/labodj/async-mqtt-client.git#v2.1.8
```

PlatformIO installs the appropriate transport for your board.

To try the ESP8266 example, install
[PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/)
and run this command from the repository root.

```bash
platformio ci --lib=. --board esp12e -O "lib_compat_mode=strict" examples/FullyFeatured-ESP8266
```

Look for `SUCCESS` in the build output. The [getting started guide](docs/1.-Getting-started.md)
also links to the ESP32 sketch and the API reference.

## Verify a download

For an immutable [release](https://github.com/labodj/async-mqtt-client/releases),
follow **Verify the download** in its notes before using the file.
The commands check the attached `async-mqtt-client.tar.gz` against the tag,
source commit and GitHub Actions workflow. The automatic source archives are
separate.
