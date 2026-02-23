#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <Adafruit_SSD1306_Cyrillic8x8.h>

// 128x64 I2C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1) delay(10);
  }

  display.clearDisplay();

  // Use our 8x8 UTF-8 renderer (pixel coords)
  gfx8x8_draw_utf8(display, 0, 0, "Привет,\nESP32!", true, 1);

  // You can mix: Adafruit text (ASCII) and our Cyrillic
  // display.setTextSize(1);
  // display.setTextColor(SSD1306_WHITE);
  // display.setCursor(0, 48);
  // display.print("ASCII OK");

  display.display();
}

void loop() {
}
