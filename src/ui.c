#include <stdio.h>
#include <unistd.h>

#include "main.h"
#include "scene.h"
#include "item.h"

int prompt(char prompt[], char text[], int max, int time) {
  printf("%s\n", prompt);
  printf("%s", text);
  int op;
  scanf("%d", &op);
  while (op > max) {
    printf("\nInvalid option. Try again: ");
    scanf("%d", &op);
  }
  sleep(time);
  return op;
}

// Text that should show separated, with a wait time
void header(char text[], int time) {
  printf("\n%s\n", text);
  sleep(time);
}

// Text that feeds a new line, with a wait time
void dialogue(char text[], int time, ...) {
  printf("%s\n", text);
  sleep(time);
}

void showScene(Scene scene) {
  printf("\n%s\n", scene.title);
  sleep(2);
  printf("\n%s\n\n", scene.description);
  sleep(5);
  return;
}

void showOptions(Option validOptions[], int len) {
  // if (len == 0) printf("[DEBUG] No options left for %s\n", scene.title);
  for (int i = 0; i < len; i++) {
    Option option = validOptions[i];
    Item item = getItem(option.item);
    printf("%d: %s (%s)\n", i, option.title, item.name);
  }
  return;
}

void showPlayer() {
  printf("\nYour items:\n");
  for (int i = 0; i < ITEMLIMIT; i++) {
    dialogue(player.items[i].name, 0);
  }
  printf("\nYour stats:\n");
  printf("Strength: %d\n", player.stats[0]);
  printf("Luck: %d\n", player.stats[1]);
  printf("Charisma: %d\n", player.stats[2]);
  sleep(3);
}


void showItemCheck() {
  
}

