#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

struct IPAddress {};
struct Esp {
  unsigned getChipId() const { return 0x123456; }
};
extern Esp ESP;
uint32_t millis();
