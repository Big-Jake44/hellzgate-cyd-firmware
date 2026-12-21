// extracted from the .ino by run.sh
uint16_t COL_BG = 0x0000;
uint16_t COL_FG = 0x3FE2;
struct NeonChoice { const char* name; uint8_t r, g, b; };
const NeonChoice NEON[] = {
  {"NEON GREEN",  0x39, 0xFF, 0x14},
  {"NEON ORANGE", 0xFF, 0x5E, 0x00},
  {"NEON PINK",   0xFF, 0x2B, 0xD6},
  {"NEON PURPLE", 0xBF, 0x00, 0xFF},
  {"NEON BLUE",   0x00, 0xB7, 0xFF},
  {"HZ Red",      0xFF, 0x00, 0x20},   // appended: index 5, RGB565 0xF804
  {"WHITE",       0xFF, 0xFF, 0xFF},   // v16.1: appended: index 6, one selectable color (not forced)
};
const int NEON_COUNT = 7;
const int HZ_RED_INDEX = 5;
int colorIndex = 0;
enum { CHAR_PUNK = 0, CHAR_LEP = 1, CHAR_EVIL = 2, CHAR_RAVEN = 3, CHAR_SANTA = 4, CHAR_COUNT = 5 };
int charIndex = CHAR_PUNK;      // NVS "chr" (default Punk)

const HzSprite* charSprite(int c) {
  return c == CHAR_PUNK ? &PUNK_SPR : (c == CHAR_EVIL ? &EVIL_SPR : (c == CHAR_RAVEN ? &RAVEN_SPR : (c == CHAR_SANTA ? &SANTA_SPR : nullptr)));
}
uint16_t lepHzColor = 0xFFFF;

uint8_t eyeRGB[3] = {90, 255, 41};       // main eye color (palette index 7)

uint8_t eyeHiRGB[3] = {231, 255, 165};   // eye highlight (palette index 8)

const uint16_t COL_SILVER = 0xB5B7;  // RGB 176,180,184 (duller than white 0xFFFF): menu chrome + v19 info labels

