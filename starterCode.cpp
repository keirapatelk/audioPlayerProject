//includes and header files
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7735.h> // Hardware-specific library for ST7735
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <SPI.h>
#include <SD.h>
#include <string>
#include <TJpg_Decoder.h>
#include <Arduino.h>
#include <cmath>
#include "AudioFileSourceSD.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

//pin assignments
const int I2S_BCLK = 32;
const int I2S_LRCK = 25;
const int I2S_DOUT = 33;
const int TFT_CS = 5;
const int TFT_RST = 22;
const int TFT_DC = 21;
const int SD_CS = 15;
const int SD_MISO = 4;
const int SD_MOSI = 23;
const int CLK = 18;

const int GPIO12_PIN = 12;
const int GPIO13_PIN = 13;
const int GPIO14_PIN = 14;
const int GPIO26_PIN = 26;
const int GPIO27_PIN = 27;
const int GPIO16_PIN = 16;
const int GPIO17_PIN = 17;

//interrupt setup and debouncers
volatile bool gpio12Flag = false;
volatile bool gpio13Flag = false;
volatile bool gpio14Flag = false;
volatile bool gpio26Flag = false;
volatile bool gpio27Flag = false;
volatile bool gpio16Flag = false;
volatile bool gpio17Flag = false;

volatile unsigned long lastGPIO12Time = 0;
volatile unsigned long lastGPIO13Time = 0;
volatile unsigned long lastGPIO14Time = 0;
volatile unsigned long lastGPIO26Time = 0;
volatile unsigned long lastGPIO27Time = 0;
volatile unsigned long lastGPIO16Time = 0;
volatile unsigned long lastGPIO17Time = 0;

const unsigned long debounceDelay = 150;

uint16_t white = tft.color565(245, 248, 249);
uint16_t black = tft.color565(0, 0, 0);

void IRAM_ATTR gpio12ISR() {
  unsigned long now = millis();
  if (now - lastGPIO12Time > debounceDelay) {
    gpio12Flag = true;
    lastGPIO12Time = now;
  }
}

void IRAM_ATTR gpio13ISR() {
  unsigned long now = millis();
  if (now - lastGPIO13Time > debounceDelay) {
    gpio13Flag = true;
    lastGPIO13Time = now;
  }
}

void IRAM_ATTR gpio14ISR() {
  unsigned long now = millis();
  if (now - lastGPIO14Time > debounceDelay) {
    gpio14Flag = true;
    lastGPIO14Time = now;
  }
}

void IRAM_ATTR gpio26ISR() {
  unsigned long now = millis();
  if (now - lastGPIO26Time > debounceDelay) {
    gpio26Flag = true;
    lastGPIO26Time = now;
  }
}

void IRAM_ATTR gpio27ISR() {
  unsigned long now = millis();
  if (now - lastGPIO27Time > debounceDelay) {
    gpio27Flag = true;
    lastGPIO27Time = now;
  }
}

void IRAM_ATTR gpio16ISR() {
  unsigned long now = millis();
  if (now - lastGPIO16Time > debounceDelay) {
    gpio16Flag = true;
    lastGPIO16Time = now;
  }
}

void IRAM_ATTR gpio17ISR() {
  unsigned long now = millis();
  if (now - lastISRTime > debounceDelay) {
    gpio17Flag = true;
    lastISRTime = now;
  }
}

// Select
void handleGPIO12() {

}

// Left
void handleGPIO13() {
    
}

// Right
void handleGPIO14() {
    
}

// Up
void handleGPIO26() {
    
}

// Down
void handleGPIO27() {
    
}

// Undo
void handleGPIO16() {
    
}

// Volume
void handleGPIO17() {
    
}

//SD Stuff
bool ignoreFolder(String folderName){
  return ((folderName == "System Volume Information") || (folderName.startsWith(".")));
}

int countSongsInFolder(String folderPath) {
  File folder = SD.open(folderPath);
  int count = 0;
  File entry = folder.openNextFile();
  while (entry) {
    if (!entry.isDirectory()) {
      String fileName = String(entry.name());
      if (!fileName.equalsIgnoreCase("Cover.jpg") &&
          !fileName.equalsIgnoreCase("Cover.jpeg")) {
          count++;
      }
    }
    entry.close();
    entry = folder.openNextFile();
  }
  folder.close();
  return count;
}

int countFoldersInRoot(){
  File root = SD.open("/");
  int count = 0;
  File entry = root.openNextFile();
  while(entry){
    if(entry.isDirectory()){
      String folderName = String(entry.name());
      if(!ignoreFolder(folderName)){
        count++;
      }
    }
    entry.close();
    entry = root.openNextFile();
  }
  root.close();
  return count;
}

void loadMusicLibrary() {
  numPlaylists = countFoldersInRoot();
  //playlistPages = (numPages + 3) / 4;
  playlists = new Playlist[numPlaylists];
  File root = SD.open("/");
  int playlistIndex = 0;
  File folder = root.openNextFile();
  while(folder){
    if (folder.isDirectory()){
      String folderName = String(folder.name());
      String playlistPath = "/" + folderName;
      if(!ignoreFolder(folderName)){
        playlists[playlistIndex].name = folderName;
        playlists[playlistIndex].numSongs = countSongsInFolder(playlistPath);
        playlists[playlistIndex].songs = new String[playlists[playlistIndex].numSongs];
        File songFolder = SD.open(playlistPath);
        if(!songFolder){
          Serial.print("Could not open playlist folder: ");
          Serial.println(playlistPath);
          folder.close();
          folder = root.openNextFile();
          continue;
        }
        int songIndex = 0;
        File song = songFolder.openNextFile();
        while (song) {
          if (!song.isDirectory()) {
            String fileName = String(song.name());
            if (
              !fileName.equalsIgnoreCase("Cover.jpg") &&
              !fileName.equalsIgnoreCase("Cover.jpeg") &&
              songIndex < playlists[playlistIndex].numSongs
            ){
              playlists[playlistIndex].songs[songIndex] = fileName;
              songIndex++;
            }
          }
          song.close();
          song = songFolder.openNextFile();
        }
        songFolder.close();
        playlistIndex++;
      }
    }
    folder.close();
    folder = root.openNextFile();
  }
  root.close();
}

bool tftOutput(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap) {
  tft.drawRGBBitmap(x, y, bitmap, w, h);
  return true;
}

// Audio related functions
bool playAudio() {
  playingPlaylist = currPlaylist;
  playingSong = currSong;
  String path = "/" + playlists[playingPlaylist - 1].name + "/" + playlists[playingPlaylist - 1].songs[playingSong - 1];
  if (mp3) {
    if (mp3->isRunning()) {
      mp3->stop();
    }
    delete mp3;
    mp3 = nullptr;
  }
  if (audioFile) {
    delete audioFile;
    audioFile = nullptr;
  }
  File test = SD.open(path);
  if (!test) {
    Serial.print("Audio file not found: ");
    Serial.println(path);
    return false;
  }
  test.close();
  audioFile = new AudioFileSourceSD(path.c_str());
  mp3 = new AudioGeneratorMP3();
  if (!mp3->begin(audioFile, audioOut)) {
    Serial.println("MP3 failed to start");
    return false;
  }
  return true;
}

// Other functions
void thickLine(int x1, int y1, int x2, int y2, uint16_t color) {
  for (int i = -2; i <= 2; i++) {
    tft.drawLine(x1, y1 + i, x2, y2 + i, color);
    tft.drawLine(x1 + i, y1, x2 + i, y2, color);
  }
}

void selectShuffle(std::string str, bool sel){
  int x;
  int y = 110;
  uint16_t color;
  if(str == "left"){
    if(sel == true){
      tft.fillCircle(30, 130, 20, dPurple);
      color = lPurple;
    }
    else if(sel == false){
      tft.fillCircle(30, 130, 20, lPurple);
      color = dPurple;
    }
    x = 10;
    thickLine(x + 8,  y + 14, x + 13, y + 14, color);
    thickLine(x + 13, y + 14, x + 24, y + 24, color);
    thickLine(x + 24, y + 24, x + 30, y + 24, color);
    tft.fillTriangle(x + 30, y + 20, x + 30, y + 28, x + 36, y + 24, color);
  }
  else if(str == "right"){
    if(sel == true){
      tft.fillCircle(208, 130, 20, dPurple);
      color = lPurple;
    }
    else if(sel == false){
      tft.fillCircle(208, 130, 20, lPurple);
      color = dPurple;
    }
    x = 188;
  }
  thickLine(x + 8,  y + 26, x + 13, y + 26, color);
  thickLine(x + 13, y + 26, x + 24, y + 16, color);
  thickLine(x + 24, y + 16, x + 30, y + 16, color);
  tft.fillTriangle(x + 30, y + 12, x + 30, y + 20, x + 36, y + 16, color);
}

void setup() {
  delay(2000);
  Serial.begin(115200);
  delay(1000);

  SPI.begin(CLK, SD_MISO, SD_MOSI);

  tft.init(width, height);
  tft.setRotation(0);
  
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  if (!SD.begin(SD_CS, SPI, 1000000)) {
    Serial.println("SD failed");
    return;
  }
  Serial.println("SD initialized!");
  
  TJpgDec.setSwapBytes(false);
  TJpgDec.setCallback(tftOutput);

  pinMode(GPIO12_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(GPIO12_PIN), gpio12ISR, FALLING);

  pinMode(GPIO13_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(GPIO13_PIN), gpio13ISR, FALLING);

  pinMode(GPIO14_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(GPIO14_PIN), gpio14ISR, FALLING);

  pinMode(GPIO26_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(GPIO26_PIN), gpio26ISR, FALLING);

  pinMode(GPIO27_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(GPIO27_PIN), gpio27ISR, FALLING);

  pinMode(GPIO16_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(GPIO16_PIN), gpio16ISR, FALLING);

  pinMode(GPIO17_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(GPIO17_PIN), gpio17ISR, FALLING);

  loadMusicLibrary();

  audioOut = new AudioOutputI2S();
  audioOut->SetPinout(I2S_BCLK, I2S_LRCK, I2S_DOUT);
  audioOut->SetGain(1.0);

  musicScreen();
}

void loop() {
  if (mp3 && mp3->isRunning()) {
    if (!mp3->loop()) {
      mp3->stop();
    }
  }

  if (gpio12Flag) {
    gpio12Flag = false;
    handleGPIO12();
  }

  if (gpio13Flag) {
    gpio13Flag = false;
    handleGPIO13();
  }

  if (gpio14Flag) {
    gpio14Flag = false;
    handleGPIO14();
  }

  if (gpio26Flag) {
    gpio26Flag = false;
    handleGPIO26();
  }

  if (gpio27Flag) {
    gpio27Flag = false;
    handleGPIO27();
  }
  
  if(gpio16Flag){
    gpio16Flag = false;
    handleGPIO16();
  }

  if(gpio17Flag){
    gpio17Flag = false;
    handleGPIO17();
  }

  if (stateFlag != WAITING) {
    if(stateFlag == MUSIC){
      musicScreen();
    }
    else if(stateFlag == PLAYLIST){
      playlistScreen(currPage, selectedPlaylist);
    }
    else if(stateFlag == SONG){
      songScreen();
    }
    stateFlag = WAITING;
  }
}