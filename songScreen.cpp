#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "songScreen.h"
#include "shared.h"
#include "pins.h"

extern Adafruit_ST7789 tft;

void songScreen() {
  // 1-based to 0-based, both indices
  Playlist& pl = playlists[currPlaylist - 1];
  Song&      s = pl.songs[currSong - 1];

  uint16_t white = tft.color565(255, 255, 255);
  uint16_t black = tft.color565(0, 0, 0);
  uint16_t grey  = tft.color565(200, 200, 200);

  tft.fillScreen(white);

  // album art placeholder, 160 wide on a 240 screen -> x = (240-160)/2 = 40
  tft.fillRoundRect(40, 40, 160, 160, 8, grey);

  tft.setTextColor(black);
  tft.setTextSize(3);
  tft.setCursor(20, 225);
  tft.print(s.title);

  tft.setTextSize(2);
  tft.setCursor(20, 270);
  if (isPlaying) tft.print("Playing");
  else           tft.print("Paused");
}