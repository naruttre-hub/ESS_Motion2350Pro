#include "ESS_Motion2350Pro.h"
#include <Adafruit_NeoPixel.h>

namespace {
constexpr int pixelCount = 2;
constexpr int pixelPin = 23;
uint32_t colors[pixelCount] = {};
int brightness = 25;

bool validIndex(int index) {
  return index >= 0 && index < pixelCount;
}

Adafruit_NeoPixel& strip() {
  static Adafruit_NeoPixel pixels(pixelCount, pixelPin, NEO_GRB + NEO_KHZ800);
  static bool initialized = false;
  if (!initialized) {
    pixels.begin();
    initialized = true;
  }
  return pixels;
}

uint8_t byteClamp(int v) {
  return static_cast<uint8_t>(v < 0 ? 0 : v > 255 ? 255 : v);
}

uint32_t pack(int r, int g, int b) {
  return (static_cast<uint32_t>(byteClamp(r)) << 16)
       | (static_cast<uint32_t>(byteClamp(g)) << 8)
       | byteClamp(b);
}

int channel(uint32_t color, int shift) {
  return (color >> shift) & 0xFFu;
}

uint8_t scaled(int value) {
  return static_cast<uint8_t>((value * brightness + 50) / 100);
}

uint32_t blend(uint32_t from, uint32_t to, int step, int steps) {
  const int r = (channel(from, 16) * (steps-step) + channel(to, 16)*step + steps/2) / steps;
  const int g = (channel(from, 8) * (steps-step) + channel(to, 8)*step + steps/2) / steps;
  const int b = (channel(from, 0) * (steps-step) + channel(to, 0)*step + steps/2) / steps;
  return pack(r,g,b);
}

void pauseStep(uint32_t ms, int step, int steps) {
  delay(ms / steps + (static_cast<uint32_t>(step) <= ms % steps ? 1u : 0u));
}

uint32_t wheel(int position) {
  position %= 768;
  const int v = position % 256;
  if (position < 256) return pack(255-v,v,0);
  if (position < 512) return pack(0,255-v,v);
  return pack(v,0,255-v);
}
}

void rgbShow() {
  auto& pixels = strip();
  for (int i=0; i<pixelCount; ++i) {
    pixels.setPixelColor(i, scaled(channel(colors[i],16)),
                           scaled(channel(colors[i],8)),
                           scaled(channel(colors[i],0)));
  }
  pixels.show();
}

void rgbSetPacked(int index, uint32_t color) {
  if (!validIndex(index)) return;
  colors[index] = color & 0xFFFFFFu;
  rgbShow();
}

void rgbSet(int index, int r, int g, int b) {
  rgbSetPacked(index, pack(r,g,b));
}

void rgbAll(int r, int g, int b) {
  const uint32_t color = pack(r,g,b);
  for (auto& value : colors) value = color;
  rgbShow();
}

void rgbOff(int index) { rgbSetPacked(index,0); }
void rgbOffAll() { rgbAll(0,0,0); }

void rgbBrightness(int percent) {
  brightness = percent < 0 ? 0 : percent > 100 ? 100 : percent;
  rgbShow();
}

int rgbGetBrightness() { return brightness; }

uint32_t rgbGetColor(int index) {
  return validIndex(index) ? colors[index] : 0;
}

void rgbFill(int first, int count, int r, int g, int b) {
  if (!validIndex(first) || count <= 0) return;
  const int n = count < pixelCount-first ? count : pixelCount-first;
  for (int i=0; i<n; ++i) colors[first+i] = pack(r,g,b);
  rgbShow();
}

void rgbClear() {
  for (auto& value : colors) value = 0;
}

void rgbBlink(int index, uint32_t color, uint32_t ms, int count) {
  if (!validIndex(index)) return;
  if (ms == 0 || count <= 0) { rgbOff(index); return; }
  for (int i=0; i<count; ++i) {
    rgbSetPacked(index,color);
    delay(ms);
    rgbOff(index);
    delay(ms);
  }
}

void rgbFade(int index, uint32_t color, uint32_t ms) {
  if (!validIndex(index)) return;
  color &= 0xFFFFFFu;
  if (ms == 0) { rgbSetPacked(index,color); return; }
  const uint32_t from = colors[index];
  const int steps = ms < 32 ? static_cast<int>(ms) : 32;
  for (int step=1; step<=steps; ++step) {
    pauseStep(ms,step,steps);
    rgbSetPacked(index,blend(from,color,step,steps));
  }
}

void rgbRainbow(uint32_t ms) {
  const int steps = ms == 0 ? 0 : ms < 96 ? static_cast<int>(ms) : 96;
  for (int i=0; i<pixelCount; ++i) colors[i] = wheel(i*384);
  rgbShow();
  for (int step=1; step<=steps; ++step) {
    pauseStep(ms,step,steps);
    for (int i=0; i<pixelCount; ++i) colors[i] = wheel(768*step/steps+i*384);
    rgbShow();
  }
}

void rgbStatus(int status) {
  switch (status) {
    case 1: rgbAll(0,0,255); break;
    case 2: rgbAll(0,255,0); break;
    case 3: rgbAll(255,128,0); break;
    case 4: rgbAll(255,0,0); break;
    case 5: rgbAll(0,255,255); break;
    default: rgbOffAll(); break;
  }
}
