#include <stdio.h>

typedef struct Game {
  int forwards; // Whether entering or exiting
  int scene; // Player's current scene
} Game;

typedef struct Player {
  int stats[3]; // Stats: strength, intelligence, dexterity
  int items[3];
} Player;

int main() {
  printf("Hello World!");
  return 0;
}

