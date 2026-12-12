#include <cassert>
#include "AsyncMqttClient.hpp"

AsyncClient* AsyncClient::instance = nullptr;
Esp ESP;
uint32_t now = 1;
uint32_t millis() { return now; }

struct Session {
  AsyncMqttClient mqtt;
  AsyncClient& tcp = *AsyncClient::instance;
  explicit Session(uint16_t keepAlive = 15) {
    mqtt.setServer("test", 1883).setKeepAlive(keepAlive).connect();
    tcp.receive({0x20, 2, 0, 0});  // CONNACK
    assert(mqtt.connected());
    tcp.wire.clear();
  }
};

int main(int argc, char** argv) {
  assert(argc == 2);
  if (!strcmp(argv[1], "acks")) {
    Session s;
    s.tcp.room = 0;
    for (uint8_t id = 1; id <= 4; ++id) s.tcp.receive({0x32, 6, 0, 1, 't', 0, id, 'x'});
    s.tcp.room = 8;
    s.tcp.poll();
    assert((s.tcp.wire == std::vector<uint8_t>{0x40, 2, 0, 1, 0x40, 2, 0, 2}));
    s.tcp.room = 8;
    s.tcp.poll();
    assert((s.tcp.wire == std::vector<uint8_t>{0x40, 2, 0, 1, 0x40, 2, 0, 2,
                                                0x40, 2, 0, 3, 0x40, 2, 0, 4}));
  } else if (!strcmp(argv[1], "fragments")) {
    Session s;
    std::vector<uint8_t> data;
    unsigned calls = 0;
    s.mqtt.onMessage([&](char* topic, char* payload, AsyncMqttClientMessageProperties props,
                         size_t length, size_t index, size_t total) {
      assert(!strcmp(topic, "ab") && props.qos == 1);
      assert(total == 4 && index == data.size());
      data.insert(data.end(), payload, payload + length);
      ++calls;
    });
    // Split the topic, packet identifier and binary payload across TCP reads.
    s.tcp.receive({0x32, 10, 0, 2, 'a'});
    s.tcp.receive({'b', 0});
    s.tcp.receive({7, 'x', 0});
    s.tcp.poll();
    assert(s.tcp.wire.empty() && calls == 1);
    s.tcp.receive({0xff, 'y'});
    s.tcp.poll();
    assert(calls == 2 && (data == std::vector<uint8_t>{'x', 0, 0xff, 'y'}));
    assert((s.tcp.wire == std::vector<uint8_t>{0x40, 2, 0, 7}));
  } else if (!strcmp(argv[1], "disconnect")) {
    Session s;
    s.tcp.room = 1;
    s.mqtt.disconnect();
    s.tcp.poll();
    assert(s.tcp.closes == 0);
    s.tcp.room = 2;
    s.tcp.poll();
    s.tcp.poll();
    assert(s.tcp.closes == 1);
    assert((s.tcp.wire == std::vector<uint8_t>{0xe0, 0}));
  } else if (!strcmp(argv[1], "keepalive")) {
    Session s(0);
    now += 60000;
    s.tcp.poll();
    s.tcp.poll();
    assert(s.mqtt.connected() && s.tcp.wire.empty());
    s.tcp.receive({0x32, 6, 0, 1, 't', 0, 1, 'x'});
    s.tcp.poll();
    assert((s.tcp.wire == std::vector<uint8_t>{0x40, 2, 0, 1}));
  } else {
    const bool rollover = !strcmp(argv[1], "rollover");
    assert(rollover || !strcmp(argv[1], "ping"));
    if (rollover) now = UINT32_MAX - 3500;
    Session s(10);
    now += 6999;
    s.tcp.poll();
    assert(s.tcp.wire.empty());
    ++now;
    s.tcp.poll();
    assert((s.tcp.wire == std::vector<uint8_t>{0xc0, 0}));
    now += 20000;
    s.tcp.poll();
    assert(s.tcp.closes == 1);
  }
}
