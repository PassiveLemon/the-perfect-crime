#ifndef MAIN_H
#define MAIN_H

#include "item.h"

typedef struct Player {
  int stats[STATCOUNT];
  Item *items[ITEMLIMIT];
} Player;

typedef struct Game {
  unsigned int seed;
  int direction; // Whether entering (0) or exiting (1)
  int difficulty; // The difficulty of checks (Higher -> Less likely to pass)
  int softlock; // If the player nav gets stuck in a loop
  char scene[16]; // Player's current scene (id)
  char prevScene[16]; // Players previous scene to try and recover from a softlock
} Game;

extern Game game;
extern Player player;

#endif

