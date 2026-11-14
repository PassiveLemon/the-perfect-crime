#include "game.h"
#include "scene.h"

typedef struct Game {
  int direction; // Whether entering or exiting
  char scene[16]; // Player's current scene (id)
  unsigned int seed;
} Game;

typedef struct Player {
  int stats[3]; // Stats: strength, intelligence, dexterity
  Item items[3];
} Player;

extern Game game;
extern Player player;

