#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "main.h"

void chooseOption(Scene scene) {
  printf("Choose your next move: ");
  int op;
  scanf("%d", &op);
  strcpy(game.scene, scene.options[op].destination);
  return;
}

// When only one option is left, play something along the lines of:
// "With no other options present, you XXXXX"
// The last option MUST always succeed

void getOptions(Scene scene) {
  for (int i = 0; i < 8; i++) {
    Option option = scene.options[i];
    if (strcmp(option.title, "") == 0) break;
    if (option.direction != game.direction) continue;
    if (option.normal == hasItem(option.item) == 1) continue;
    printf("%d: %s\n", i, option.title);
  }
  chooseOption(scene);
  return;
}

void getScene(char id[]) {
  for (int i = 0; i < 8; i++) {
    Scene scene = scenes[i];
    if (strcmp(scene.id, id) != 0) continue;
    printf("\n%s\n\n", scene.title);
    getOptions(scene);
    return;
  }
  printf("Invalid scene '%s'", id);
  return;
}

void stage() {
  while (strcmp(game.scene, "escape") != 0) {
    if (strcmp(game.scene, "diamond") != 0) getScene(game.scene);
    else {
      printf("You got the diamond. Now escape PLACEHOLDER");
      game.direction = 1;
      getScene("show");
    }
  };
  return;
}

