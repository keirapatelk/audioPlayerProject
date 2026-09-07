#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include "pins.h"
#include "input.h"
#include "shared.h"
#include "songScreen.h"

Adafruit_ST7789 tft = Adafruit_ST7789(LCD_CS, LCD_DC, LCD_RST);

// Stand-in data. Replace with the team's real playlists later.
Playlist playlists[] = {
  { "Test Playlist", 4, { {"Song One"}, {"Song Two"}, {"Song Three"}, {"Song Four"} } }
};
int  currPlaylist  = 1;   // 1-BASED
int  currSong      = 1;   // 1-BASED
int  currentScreen = SONG;
int  stateFlag     = SONG;
bool isPlaying     = false;

void setup() {
  inputBegin();
  tft.init(240, 320);
  songScreen();
}

void loop() {
  Button b = getButton();
  if (b != BTN_NONE) handleButton(b);

  if (stateFlag == SONG) {
    stateFlag = WAITING;        // clear the redraw request
    songScreen();
    Serial.print("song ");
    Serial.print(currSong);
    Serial.print(" ");
    Serial.println(isPlaying ? "playing" : "paused");
  }
}

void handleButton(Button b) {
  if (currentScreen != SONG) return;   // gated per screen

  int numSongs = playlists[currPlaylist - 1].numSongs;

  switch (b) {
    case BTN_RIGHT:
      currSong++;
      if (currSong > numSongs) currSong = 1;
      stateFlag = SONG;
      break;

    case BTN_LEFT:
      currSong--;
      if (currSong < 1) currSong = numSongs;
      stateFlag = SONG;
      break;

    case BTN_SELECT:
      isPlaying = !isPlaying;
      stateFlag = SONG;
      break;

    case BTN_BACK:
      currentScreen = PLAYLIST;
      stateFlag = PLAYLIST;
      break;

    default:
      break;
  }
}