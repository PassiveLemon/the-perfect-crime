#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "scene.h"

void getOptions(Scene scene) {
  for (int i = 0; i < 8; i++) {
    Option option = scene.options[i];
    if (strcmp(option.title, "") == 0) break;
    printf("%d: %s\n", i, option.title);
  }
  printf("Choose your next move: ");
  int op;
  scanf("%d", &op);
  printf("%s", scene.options[op].fDialogue);
}

void changeScene(char name[]) {
  for (int i = 0; i < 8; i++) {
    Scene scene = scenes[i];
    if (strcmp(scene.name, name) == 0) {
      printf("%s\n\n", scene.title);
      getOptions(scene);
    }
  }
}

void begin() {
  printf("%s\n", start);
  printf("Press any key to begin\n");
  scanf("begin");
  changeScene("perimeter");
}

// When starting/restarting a scene, effectively regenerate the whole scene with the new game/player state

