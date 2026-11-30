#include <string.h>
#include <unistd.h>

#include "main.h"
#include "item.h"
#include "scene.h"
#include "ui.h"

// Remove an option from the scene
void removeOption(Scene scene, Option option) {
  // printf("[DEBUG] Option title: %s, item: %s\n", option.title, option.item);
  for (int i = 0; i < SCENECOUNT; i++) {
    if (strcmp(scenes[i].id, scene.id) != 0) continue;
    for (int j = 0; j < SCENEOPTIONCOUNT; j++) {
      // Option sceneOption = scenes[i].options[j];
      // printf("[DEBUG] Scene Option title: %s, item: %s\n", sceneOption.title, sceneOption.item);
      if ((strcmp(scenes[i].options[j].item, option.item) == 0) && (strcmp(scenes[i].options[j].title, option.title) == 0)) {
        scenes[i].options[j] = dummyOption;
        break;
      }
    }
  }
  return;
}

void chooseOption(Scene scene, Option validOptions[], int len) {
  if (len > 1) {
    int op = prompt("", "Choose your next move: ", len, 1);
    Option option = validOptions[op];
    // Does the option need to check an item?
    int result, itemCheck = 0;
    Item item = getItem(option.item);
    if ((strcmp(option.item, "") != 0) && (item.roll != 0)) {
      // printf("[DEBUG] Option item: %s\n", item.name);
      itemCheck = 1;
      result = checkItem(item);
    }
    if (result == 0) {
      header(option.dialogue, 5);
      strcpy(game.prevScene, game.scene);
      strcpy(game.scene, option.destination);
    } else {
      header(option.failDialogue, 5);
      removeOption(scene, option);
      dialogue("This option is no longer available.", 1);
      if ((itemCheck == 1) && (item.roll == 0)) {
        removeItem(item);
        dialogue("This item is no longer available.", 1);
      }
      dialogue("Resetting the scene...", 1);
    }
  } else {
    Option option = validOptions[0];
    header("With no other options available...", 2);
    dialogue(option.dialogue, 5);
    strcpy(game.prevScene, game.scene);
    strcpy(game.scene, option.destination);
  }
  return;
}

void getOptions(Scene scene) {
  Option validOptions[SCENEOPTIONCOUNT] = { };
  int len = 0;
  for (int i = 0; i < SCENEOPTIONCOUNT; i++) {
    Option option = scene.options[i];
    // printf("[DEBUG] Scene option %d: %s\n", i, option.title);
    if (option.direction != game.direction) continue; // Wrong direction
    if (strcmp(option.title, "") == 0) continue; // No item use
    Item item = getItem(option.item);
    if (strcmp(option.item, "") != 0) { // Needs item
      if ((item.roll == 0) && (hasItem(item) == 1)) continue; // Is not stat and player doesnt have item
    }
    validOptions[len] = option;
    len++;
  }
  if (len == 0) {
    game.softlock = 1;
    return;
  }
  showOptions(validOptions, len);
  chooseOption(scene, validOptions, len);
  return;
}

void getScene(char id[]) {
  for (int i = 0; i < SCENECOUNT; i++) {
    Scene scene = scenes[i];
    if (strcmp(scene.id, id) != 0) continue;
    showScene(scene);
    getOptions(scene);
    return;
  }
  // printf("[DEBUG] Invalid scene: %s", id);
  return;
}

