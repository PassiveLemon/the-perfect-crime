typedef struct Option {
  int direction; // Whether the option shows on enter or exit
  int normal; // Whether the option is a normal scene type or unlocked by an item
  char item[32]; // Item (id) that unlocks the option
  char title[32]; // Displayed title of the option
  char destination[16]; // The scene the option leads to
  char dialogue[256]; // Describes what the option ends up doing
} Option;

typedef struct Scene {
  char id[16]; // Short name for internal use
  char title[32]; // Displayed name of the scene
  char description[256]; // Describes the scenery and story
  Option options[8]; // The possible play options for the scene
} Scene;

extern Scene scenes[];
extern void stage();

