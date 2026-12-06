#ifndef SCENE_H
#define SCENE_H

typedef struct Option {
  int direction; // Whether the option shows on enter (0) or exit (1)
  char item[32]; // Item (id) that unlocks the option
  char title[48]; // Displayed title of the option
  char destination[16]; // The scene the option leads to
  char dialogue[256]; // Describes what happens when the option succeeds
  char failDialogue[256]; // Describes what happens when the option fails
} Option;

typedef struct Scene {
  char id[16]; // Short name for internal use
  char title[32]; // Displayed name of the scene
  char description[256]; // Describes the scenery and story
  Option options[16]; // The possible play options for the scene
} Scene;

#define SCENECOUNT 8 // The number of scenes
#define SCENEOPTIONCOUNT 16 // The number of possible scene options

extern Scene scenes[];
extern Option dummyOption;

extern void getScene(char id[]);

#endif

