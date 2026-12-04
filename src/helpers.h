#ifndef HELPERS_H
#define HELPERS_H

#include <cstdint>
#include <vector>

typedef struct {
  int x;
  int y;
} Pixel;

typedef struct {
  uint8_t red;
  uint8_t green;
  uint8_t blue;
  uint8_t alpha;
} RGBA;

typedef struct std::vector<RGBA> FrameBuffer;

#endif
