#pragma once

#include "Arduino.h"
#include <algorithm>
#include <vector>

// Exercise the library's public interface and real MQTT parser with a bounded TCP buffer.
class AsyncClient {
 public:
  static AsyncClient* instance;
  AsyncClient() { instance = this; }
  size_t room = 128;
  std::vector<uint8_t> wire;
  unsigned closes = 0;
  size_t space() const { return room; }
  size_t add(const char* bytes, size_t count) {
    if (count > room) return 0;
    wire.insert(wire.end(), bytes, bytes + count);
    room -= count;
    return count;
  }
  bool send() { return true; }
  void close(bool) { ++closes; disconnect_(context_, this); }
  template<typename T> void connect(T, uint16_t) { connect_(context_, this); }
  void poll() { poll_(context_, this); }
  void receive(std::vector<uint8_t> packet) { data_(context_, this, packet.data(), packet.size()); }

  using Callback = void (*)(void*, AsyncClient*);
  using Data = void (*)(void*, AsyncClient*, void*, size_t);
  void onConnect(Callback cb, void* ctx) { connect_ = cb; context_ = ctx; }
  void onDisconnect(Callback cb, void*) { disconnect_ = cb; }
  void onPoll(Callback cb, void*) { poll_ = cb; }
  void onData(Data cb, void*) { data_ = cb; }
  template<typename T> void onAck(T, void*) {}
  template<typename T> void onError(T, void*) {}
  template<typename T> void onTimeout(T, void*) {}
 private:
  void* context_ = nullptr;
  Callback connect_, disconnect_, poll_;
  Data data_;
};
