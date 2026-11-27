#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "main.h"
#include "item.h"
#include "scene.h"

void removeOption(Scene scene, Option option) {
  // printf("[DEBUG] Option title: %s, item: %s\n", option.title, option.item);
  for (int i = 0; i < SCENECOUNT; i++) {
    if (strcmp(scenes[i].id, scene.id) != 0) continue;
    for (int j = 0; j < SCENEOPTIONCOUNT; j++) {
      // Option sceneOption = scenes[i].options[j];
      // printf("[DEBUG] Scene Option title: %s, item: %s\n", sceneOption.title, sceneOption.item);
      if ((strcmp(scenes[i].options[j].item, option.item) == 0) && (strcmp(scenes[i].options[j].title, option.title) == 0)) {
        printf("This option is no longer available.\n");
        scenes[i].options[j] = dummyOption;
        break;
      }
    }
  }
  return;
}

void chooseOption(Scene scene, Option validOptions[], int len) {
  if (len > 1) {
    printf("Choose your next move: ");
    int op;
    scanf("%d", &op);
    while (op >= len) {
      printf("Invalid option. Try again: ");
      scanf("%d", &op);
    }
    Option option = validOptions[op];
    // Does the option need to check an item?
    int result, itemCheck = 0;
    Item item = getItem(option.item);
    if (strcmp(item.id, "") != 0) {
      // printf("[DEBUG] Option item: %s\n", item.name);
      itemCheck = 1;
      result = checkItem(item);
    }
    if (result == 0) {
      printf("\n%s\n", option.dialogue);
      strcpy(game.scene, option.destination);
    } else {
      printf("\n%s\n", option.failDialogue);
      removeOption(scene, option);
    }
    if (itemCheck == 1) removeItem(item);
  } else {
    Option option = validOptions[0];
    printf("With no other options available, PLACEHOLDER\n");
    printf("\n%s\n", option.dialogue);
    strcpy(game.scene, option.destination);
  }
  return;
}

void showOptions(Scene scene) {
  Option validOptions[SCENEOPTIONCOUNT] = { };
  int len = 0;
  for (int i = 0; i < SCENEOPTIONCOUNT; i++) {
    Option option = scene.options[i];
    // printf("[DEBUG] Scene option %d: %s\n", i, option.title);
    if (option.direction != game.direction) continue;
    if (strcmp(option.title, "") == 0) continue;
    Item item = getItem(option.item);
    if ((strcmp(option.item, "") != 0) && (hasItem(item) == 1)) continue;
    validOptions[len] = option;
    len++;
  }
  if (len == 0) {
    // printf("[DEBUG] No options left for %s\n", scene.title);
  }
  for (int i = 0; i < len; i++) {
    Option option = validOptions[i];
    printf("%d: %s\n", i, option.title);
  }
  chooseOption(scene, validOptions, len);
  return;
}

void openScene(char id[]) {
  for (int i = 0; i < SCENECOUNT; i++) {
    Scene scene = scenes[i];
    if (strcmp(scene.id, id) != 0) continue;
    printf("\n%s\n", scene.title);
    printf("\n%s\n\n", scene.description);
    showOptions(scene);
    return;
  }
  // printf("[DEBUG] Invalid scene: %s", id);
  return;
}

