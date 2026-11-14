typedef struct Option {
  int forwards; // Whether the option shows on enter or exit
  int normal; // Whether the option is a normal scene type or unlocked by an item
  int item; // Item (id) that unlocks the option
  char title[32]; // Displayed title of the option
  char destination[32]; // The scene the option leads to
  char fDialogue[128]; // Describes what the option ends up doing, separate for forwards and reverse
  char rDialogue[128];
} Option;

typedef struct Scene {
  char name[16]; // Short name for internal use, not displayed
  char title[32]; // Displayed name of the scene
  char description[128]; // Describes the scenery and story
  Option options[8];
} Scene;

extern Scene scenes[];
extern char start[];
extern char finish[];

extern void changeScene(char name[]);
extern void begin();

