#ifndef SHARED_H
#define SHARED_H

#include <Arduino.h>

// Screen states. Team's enum, redeclare here until their file lands.
enum State { WAITING = 0, MUSIC, PLAYLIST, SONG };

struct Song {
  const char* title;
};

struct Playlist {
  const char* name;
  int numSongs;
  Song songs[10];
};

// STAND-INS. Delete when the team's real definitions arrive.
extern Playlist playlists[];
extern int currPlaylist;   // 1-BASED
extern int currSong;       // 1-BASED
extern int currentScreen;
extern int stateFlag;
extern bool isPlaying;

#endif