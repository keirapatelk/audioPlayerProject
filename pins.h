#ifndef PINS_H
#define PINS_H

// Shared SPI
#define PIN_SCK         18
#define PIN_MOSI        23
#define PIN_MISO        19

// LCD (Waveshare 2inch ST7789V)
#define LCD_CS          21
#define LCD_DC          22
#define LCD_RST          4
// BL wired straight to 3V3

// microSD
#define SD_CS           15

// I2S DAC (PCM5102A). SCK on the DAC goes to GND, not a pin.
#define I2S_BCK         32
#define I2S_LRCK        25
#define I2S_DIN         33

// Buttons
#define PIN_BTN_UP      26
#define PIN_BTN_DOWN    27
#define PIN_BTN_LEFT    13
#define PIN_BTN_RIGHT   14
#define PIN_BTN_SELECT  16
#define PIN_BTN_BACK    17
#define PIN_BTN_VOLUME  35   // input only, needs external 10k to 3V3

#endif