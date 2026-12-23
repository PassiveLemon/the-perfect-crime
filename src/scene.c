#include <stdio.h>
#include <string.h>

#include "main.h"
#include "item.h"
#include "scene.h"
#include "ui.h"

// Remove an option from the scene
static void removeOption(Scene *scene, Option *option) {
  // Find the scene
  for (int i = 0; i < SCENECOUNT; i++) {
    if (strcmp(scenes[i].id, scene->id) != 0) continue;
    // Find and remove the option
    for (int j = 0; j < SCENEOPTIONCOUNT; j++) {
      if ((strcmp(scenes[i].options[j].item, option->item) == 0) && (strcmp(scenes[i].options[j].title, option->title) == 0)) {
        scenes[i].options[j] = dummyOption;
        break;
      }
    }
    break;
  }
  return;
}

static void chooseOption(Scene *scene, Option *validOptions[], int len) {
  if (len > 1) {
    int op = prompt("", "Choose your next move: ", (len - 1), 1);
    Option *option = validOptions[op];
    int result = 0;
    int itemCheck = 0;
    Item *item = getItem(option->item);
    // If the option needs to check an item, set flags
    if (item == NULL) {
      result = 0;
    } else if ((strcmp(option->item, "") != 0) && (item->roll != 0)) {
      itemCheck = 1;
      result = checkItem(item);
    }
    if (result == 0) {
      header(option->dialogue, 5);
      strcpy(game.prevScene, game.scene);
      strcpy(game.scene, option->destination);
    } else {
      header(option->failDialogue, 5);
      removeOption(scene, option);
      dialogue("This option is no longer available.", 1);
      // Remove the item if it was required
      if (itemCheck == 1) {
        removeItem(item);
        dialogue("This item is no longer available.", 1);
      }
      dialogue("Resetting the scene...", 1);
    }
  } else {
    Option *option = validOptions[0];
    header("With no other options available...", 2);
    dialogue(option->dialogue, 5);
    strcpy(game.prevScene, game.scene);
    strcpy(game.scene, option->destination);
  }
  return;
}

static void getOptions(Scene *scene) {
  Option *validOptions[SCENEOPTIONCOUNT] = { };
  int len = 0;
  for (int i = 0; i < SCENEOPTIONCOUNT; i++) {
    Option *option = &scene->options[i];
    if (option == NULL) continue; // Empty option
    if (strcmp(option->title, "") == 0) continue; // Bad option
    if (option->direction != game.direction) continue; // Wrong direction
    Item *item = getItem(option->item);
    if ((item != NULL) && (item->roll == 0) && (hasItem(item) == 1)) continue; // Needs item and player doesnt have item (Stats ignored)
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
	  Scene *scene = &scenes[i];
	  if (strcmp(scene->id, id) != 0) continue;
	  showScene(scene);
	  getOptions(scene);
	  return;
  }
  printf("[DEBUG] Bad scene: %s\n", id);
  return;
}

