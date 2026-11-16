#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "main.h"

void chooseOption(Scene scene, int count, Option last) {
  if (count > 1) {
    printf("Choose your next move: ");
    int op;
    scanf("%d", &op);
    Option option = scene.options[op];
    Item item = getItem(option.item);
    int result = checkItem(getItem(option.item));
    strcpy(game.scene, option.destination);
  } else {
    printf("With no other options available, PLACEHOLDER");
    strcpy(game.scene, last.destination);
  }
  return;
}

void getOptions(Scene scene) {
  int i = 0;
  Option last;
  // No scene has more options than the number of scenes themselves, so reusing the const
  for (; i < SCENECOUNT; i++) {
    Option option = scene.options[i];
    Item item = getItem(option.item);
    if (strcmp(option.title, "") == 0) break;
    if (option.direction != game.direction) continue;
    if ((strcmp(option.item, "") != 0) && (hasItem(item) == 1)) continue;
    printf("%d: %s\n", i, option.title);
    last = option;
  }
  chooseOption(scene, i, last);
  return;
}

void getScene(char id[]) {
  for (int i = 0; i < SCENECOUNT; i++) {
    Scene scene = scenes[i];
    if (strcmp(scene.id, id) != 0) continue;
    printf("\n%s\n", scene.title);
    printf("\n%s\n\n", scene.description);
    getOptions(scene);
  }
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

