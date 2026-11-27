#ifndef MAIN_H
#define MAIN_H

#include "item.h"

#define STATLIMIT 3
#define ITEMLIMIT 3

typedef struct Player {
  int stats[STATLIMIT]; // Stats: strength, intelligence, dexterity
  Item items[ITEMLIMIT];
} Player;

typedef struct Game {
  int direction; // Whether entering (0) or exiting (1)
  char scene[16]; // Player's current scene (id)
  unsigned int seed;
} Game;

extern Game game;
extern Player player;

#endif

