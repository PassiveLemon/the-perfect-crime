#include <stdio.h>
#include <time.h>

#include "main.h"

Game game = { 0, "perimeter", 0 };
Player player = { { 0, 0, 0 }, { } };

int main() {
  printf("Welcome to the perfect crime...\n\n");
  printf("Press any key to begin ");
  scanf("begin");
  printf("\nPLACEHOLDER\n");
  game.seed = time(0);
  initialize();
  stage();
  printf("You managed to escape with the diamond PLACEHOLDER");
  return 0;
}

