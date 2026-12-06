#include <string.h>

#include "main.h"
#include "scene.h"
#include "ui.h"
#include "uart.h"

#include "item.h" // REMOVE

Game game = { 0, 0, 0, 0, "perimeter" };
Player player = { { 0, 0, 0 }, { } };

int main() {
  initHW();
  int r = rd(0, 10);
  char buf[4];
  snprintf(buf, sizeof(buf), "%d", r);
  send(buf);
  dialogue(welcome, 0);
  int op = prompt("0: Start\r\n1: Exit", "Choose an option: ", 1, 0);
  if (op == 1) return 0;
  game.difficulty = prompt("0: Easy\r\n1: Normal\r\n2: Hard", "Choose a difficulty: ", 2, 1) + 1;
  header(intro, 10000);
  art(title, 3000);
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
      art(diamondArt, 0);
      header(diamond, 5000);
      game.direction = 1;
      getScene("show");
    }
  };
  art(victoryArt, 0);
  header(victory, 0);
  return 0;
}
