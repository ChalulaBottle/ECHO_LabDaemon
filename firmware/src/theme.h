#pragma once
#include <lvgl.h>

// Design tokens — single source of truth for UI colors. Anthropic-inspired
// dark palette, AMOLED-friendly (true black bg).
#define THEME_BG       lv_color_hex(0x000000)   // screen background
#define THEME_PANEL    lv_color_hex(0x1f1f1e)   // card/zone fill
#define THEME_TEXT     lv_color_hex(0xfaf9f5)   // primary text
#define THEME_DIM      lv_color_hex(0xb0aea5)   // secondary text
#define THEME_ACCENT   lv_color_hex(0xd97757)   // brand terra-cotta
#define THEME_GREEN    lv_color_hex(0x788c5d)
#define THEME_AMBER    lv_color_hex(0xd97757)
#define THEME_RED      lv_color_hex(0xc0392b)
#define THEME_BAR_BG   lv_color_hex(0x2a2a28)   // unfilled bar track
#define THEME_TEAL     lv_color_hex(0x35e0c0)   // ECHO accent: the music card's touch transport labels
#define THEME_PRESSED  lv_color_hex(0x3d3d3a)   // a touch button while a finger is on it

// The ECHO usage screen (ui.cpp init_usage_screen): cards, their rim, the bar
// track, and the text pair. The one accent is THEME_TEAL.
#define THEME_ECHO_CARD   lv_color_hex(0x06090b)
#define THEME_ECHO_RIM    lv_color_hex(0x1f2a2d)
#define THEME_ECHO_TRACK  lv_color_hex(0x11191b)
#define THEME_ECHO_TEXT   lv_color_hex(0xe4e8ea)
#define THEME_ECHO_DIM    lv_color_hex(0x8a969b)
