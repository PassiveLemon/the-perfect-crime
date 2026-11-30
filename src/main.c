#include <string.h>
#include <time.h>
#include <unistd.h>

#include "main.h"
#include "item.h"
#include "scene.h"
#include "ui.h"

Game game = { 0, 0, 0, 0, "perimeter" };
Player player = { { 0, 0, 0 }, { } };

int main() {
  dialogue(welcome, 0);
  int op = prompt("0: Start\n1: Exit", "Choose an option: ", 1, 0);
  if (op == 1) return 0;
  game.difficulty = prompt("0: Easy\n1: Normal\n2: Hard", "Choose a difficulty: ", 2, 1) + 1;
  header(intro, 10);
  header(title, 3);
  game.seed = time(0);
  initItems();
  showPlayer();
  while (strcmp(game.scene, "escape") != 0) {
    // printf("[DEBUG] Stage scene: %s\n", game.scene);
    // printf("[DEBUG] direction: %d\n", game.direction);
    if (strcmp(game.scene, "diamond") != 0) {
      if (game.softlock == 1) {
        dialogue("[ERROR] Softlock detected, backtracking...", 0);
        getScene(game.prevScene);
      }
      getScene(game.scene);
    } else {
      header(diamondArt, 0);
      header(diamond, 5);
      game.direction = 1;
      getScene("show");
    }
  };
  header(victoryArt, 0);
  header(victory, 5);
  return 0;
}

