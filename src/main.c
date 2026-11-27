#include <stdio.h>
#include <string.h>
#include <time.h>

#include "main.h"
#include "item.h"
#include "scene.h"

Game game = { 0, "perimeter", 0 };
Player player = { { 0, 0, 0 }, { } };

int main() {
  printf("Welcome to the perfect crime...\n\n");
  printf("Press any key to begin ");
  scanf("begin");
  printf("\nPLACEHOLDER\n");
  game.seed = time(0);
  initItems();
  while (strcmp(game.scene, "escape") != 0) {
    // printf("[DEBUG] Stage scene: %s\n", game.scene);
    // printf("[DEBUG] direction: %d\n", game.direction);
    if (strcmp(game.scene, "diamond") != 0) {
      openScene(game.scene);
    } else {
      printf("\nYou got the diamond. Now escape PLACEHOLDER\n");
      game.direction = 1;
      openScene("show");
    }
  };
  printf("\nYou managed to escape with the diamond PLACEHOLDER\n");
  return 0;
}

