#pragma once
#include <vector>
// Host stand-in for TFT_eSPI 2.5.43: a 16-bit framebuffer. Draw calls mirror the library's semantics for the calls
// v19_draw.h makes (setAddrWindow + pushColors/pushColor stream, fillRect, drawRect, drawFastH/VLine, drawRoundRect
// with TFT_eSPI's own drawCircleHelper, color565).
struct FakeTFT {
  int W = 320, H = 240;
  std::vector<uint16_t> fb = std::vector<uint16_t>(320 * 240, 0);
  int wx = 0, wy = 0, ww = 0, wh = 0, wc = 0;
  long pushes = 0;
  void setSize(int w, int h) { W = w; H = h; fb.assign(w * h, 0xF81F); }
  int width() const { return W; }
  int height() const { return H; }
  void startWrite() {}
  void endWrite() {}
  static uint16_t color565(uint8_t r, uint8_t g, uint8_t b) { return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3); }
  void drawPixel(int x, int y, uint16_t c) { if (x >= 0 && y >= 0 && x < W && y < H) fb[y * W + x] = c; }
  void setAddrWindow(int x, int y, int w, int h) { wx = x; wy = y; ww = w; wh = h; wc = 0; }
  void pushColor(uint16_t c) { if (ww > 0) { drawPixel(wx + wc % ww, wy + wc / ww, c); wc++; pushes++; } }
  void pushColors(uint16_t* d, uint32_t n, bool swap) { (void)swap; for (uint32_t i = 0; i < n; i++) pushColor(d[i]); }
  void fillRect(int x, int y, int w, int h, uint16_t c) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) drawPixel(x + i, y + j, c); }
  void drawFastHLine(int x, int y, int w, uint16_t c) { fillRect(x, y, w, 1, c); }
  void drawFastVLine(int x, int y, int h, uint16_t c) { fillRect(x, y, 1, h, c); }
  void drawRect(int x, int y, int w, int h, uint16_t c) { drawFastHLine(x, y, w, c); drawFastHLine(x, y + h - 1, w, c); drawFastVLine(x, y, h, c); drawFastVLine(x + w - 1, y, h, c); }
  void drawCircleHelper(int x0, int y0, int rr, uint8_t cornername, uint16_t color) {
    if (rr <= 0) return;
    int f = 1 - rr, ddF_x = 1, ddF_y = -2 * rr, xe = 0, xs = 0, len = 0;
    do {
      while (f < 0) { ++xe; f += (ddF_x += 2); }
      f += (ddF_y += 2);
      if (xe - xs == 1) {
        if (cornername & 0x1) { drawPixel(x0 - xe, y0 - rr, color); drawPixel(x0 - rr, y0 - xe, color); }
        if (cornername & 0x2) { drawPixel(x0 + rr, y0 - xe, color); drawPixel(x0 + xs + 1, y0 - rr, color); }
        if (cornername & 0x4) { drawPixel(x0 + xs + 1, y0 + rr, color); drawPixel(x0 + rr, y0 + xs + 1, color); }
        if (cornername & 0x8) { drawPixel(x0 - rr, y0 + xs + 1, color); drawPixel(x0 - xe, y0 + rr, color); }
      } else {
        len = xe - xs++;
        if (cornername & 0x1) { drawFastHLine(x0 - xe, y0 - rr, len, color); drawFastVLine(x0 - rr, y0 - xe, len, color); }
        if (cornername & 0x2) { drawFastVLine(x0 + rr, y0 - xe, len, color); drawFastHLine(x0 + xs, y0 - rr, len, color); }
        if (cornername & 0x4) { drawFastHLine(x0 + xs, y0 + rr, len, color); drawFastVLine(x0 + rr, y0 + xs, len, color); }
        if (cornername & 0x8) { drawFastVLine(x0 - rr, y0 + xs, len, color); drawFastHLine(x0 - xe, y0 + rr, len, color); }
      }
      xs = xe;
    } while (xe < rr--);
  }
  void drawRoundRect(int x, int y, int w, int h, int r, uint16_t color) {
    drawFastHLine(x + r, y, w - r - r, color); drawFastHLine(x + r, y + h - 1, w - r - r, color);
    drawFastVLine(x, y + r, h - r - r, color); drawFastVLine(x + w - 1, y + r, h - r - r, color);
    drawCircleHelper(x + r, y + r, r, 1, color); drawCircleHelper(x + w - r - 1, y + r, r, 2, color);
    drawCircleHelper(x + w - r - 1, y + h - r - 1, r, 4, color); drawCircleHelper(x + r, y + h - r - 1, r, 8, color);
  }
  void save(const char* path) { FILE* f = fopen(path, "wb"); fprintf(f, "%d %d\n", W, H); fwrite(fb.data(), 2, fb.size(), f); fclose(f); }
};
