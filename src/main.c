#include <string.h>
#include <time.h>

#include "main.h"
#include "scene.h"
#include "ui.h"

Game game = { 0, 0, 0, 0, "perimeter" };
Player player = { { 0, 0, 0 }, { } };

int main(void) {
  game.seed = time(0);
  while (1) {
    dialogue(welcome, 0);
    int op = prompt("0: Start\r\n1: Exit", "Choose an option: ", 1, 0);
    if (op == 1) break;
    game.difficulty = prompt("0: Easy\r\n1: Normal\r\n2: Hard", "Choose a difficulty: ", 2, 1) + 1;
    header(intro, 10);
    header(title, 3);
    initPlayer();
    showPlayer();
    while (strcmp(game.scene, "escape") != 0) {
      if (strcmp(game.scene, "diamond") != 0) {
        if (game.softlock == 1) {
          dialogue("[ERROR] Softlock detected, backtracking...", 0);
          getScene(game.prevScene);
        }
        getScene(game.scene);
      } else {
        header(diamondArt, 1);
        header(diamond, 5);
        game.direction = 1;
        getScene("show");
      }
    };
    header(victoryArt, 1);
    header(victory, 3);
  }
  return 0;
}

