#pragma once
// host shim for the Arduino bits the sprite / font / bg headers use
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#define PROGMEM
#define pgm_read_byte(p) (*(const uint8_t*)(p))
#define pgm_read_word(p) (*(const uint16_t*)(p))
#define pgm_read_dword(p) (*(const uint32_t*)(p))
#define TFT_BLACK 0x0000
