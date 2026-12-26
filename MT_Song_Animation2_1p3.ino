// ============================================================
//                     MT TECH BUILDS
//              ESP32 & Arduino | DIY Electronics
//                 Instagram: @_mt_tech_builds15
// ============================================================
// Song animation + MT EDITS outro for a 1.3" 128x64 I2C OLED (SH1106 / SSD1306)
// Uses the U8g2 library (install from Arduino Library Manager).
// Wiring: VCC -> 3.3V, GND -> GND, SDA -> GPIO 21, SCL -> GPIO 22
// Animation: 375 frames at 15 fps (about 25 seconds, ends with MT EDITS), loops forever.
// ============================================================

#include <Wire.h>
#include <U8g2lib.h>
#include "animation.h"

// ---- SETTINGS: change these if the screen stays blank ----
#define OLED_CONTROLLER_SH1106   1    // 1 = SH1106 (most 1.3"), 0 = SSD1306
#define OLED_I2C_ADDR            0x3C // try 0x3D if blank
#define PIN_SDA                  21
#define PIN_SCL                  22
// -----------------------------------------------------------

#if OLED_CONTROLLER_SH1106
U8G2_SH1106_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
#else
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
#endif

void playGIF(const AnimatedGIF* gif) {
  int offX = (128 - (int)gif->width) / 2;
  int offY = (64 - (int)gif->height) / 2;
  if (offX < 0) offX = 0;
  if (offY < 0) offY = 0;

  const uint16_t bytesPerRow = (gif->width + 7) / 8;

  for (uint16_t frame = 0; frame < gif->frame_count; frame++) {
    uint32_t frameStart = millis();

    display.clearBuffer();

    for (uint16_t y = 0; y < gif->height; y++) {
      for (uint16_t bx = 0; bx < bytesPerRow; bx++) {
        uint8_t b = pgm_read_byte(&(gif->frames[frame][y * bytesPerRow + bx]));
        if (b == 0) continue; // empty byte, nothing to draw
        for (uint8_t bit = 0; bit < 8; bit++) {
          if (b & (0x80 >> bit)) {
            display.drawPixel(bx * 8 + bit + offX, y + offY);
          }
        }
      }
    }

    display.sendBuffer();

    // wait only for the time left in this frame, so playback keeps the right speed
    uint32_t elapsed = millis() - frameStart;
    if (elapsed < gif->delays[frame]) delay(gif->delays[frame] - elapsed);
  }
}

void setup() {
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  display.setI2CAddress(OLED_I2C_ADDR * 2); // U8g2 wants the 8-bit address
  display.begin();
  display.setContrast(255);
}

void loop() {
  playGIF(&Song2_gif);
}
