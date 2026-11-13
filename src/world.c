// All of the world data

typedef struct SceneItem {
  int id; // The item id (It's index in the global item list)
  char fDialogue[128]; // Describes what the option ends up doing, separate for forwards and reverse
  char rDialogue[128];
} SceneItem;

typedef struct Option {
  int forwards; // Whether the option shows on enter or exit
  int normal; // Whether the option is a normal scene type or unlocked by an item
  char title[16]; // Displayed title of the option
  char destination[16]; // The scene the option leads to
  SceneItem item; // Items that unlock the option
} Option;

typedef struct Scene {
  char title[16]; // Displayed name of the scene
  char description[128]; // Describes the scenery and story
  Option options[8];
} Scene;

char start[] = "Welcome to the perfect crime... PLACEHOLDER";
char finish[] = "You managed to escape with the diamond, PLACEHOLDER";

Scene scenes[] = {
  { 
    "Museum perimeter",
    "DESCRIPTION",
    {
      { 1, 1, "Sewers", "sewer", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Vents", "vents", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Lobby", "lobby", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
  {
    "Sewer",
    "You enter the sewers. It is dark, damp, and smelly. In the faint lighting through the grate, you can see PLACEHOLDER",
    {
      { 0, 1, "Museum perimeter", "perimeter", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Bathroom", "bathroom", {
        0,
        "Using your screwdriver, you slowly and quietly unscrew the vent, somehow from inside the vent! Anyways... PLACEHOLDER",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Janitors closet", "closet", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
  { 
    "Vents",
    "DESCRIPTION",
    {
      { 0, 1, "Museum perimeter", "perimeter", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Janitors closet", "closet", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Bathroom", "bathroom", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Show floor", "show", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
  { 
    "Lobby",
    "DESCRIPTION",
    {
      { 0, 1, "Museum perimeter", "perimeter", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Janitors closet", "closet", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Bathroom", "bathroom", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Show floor", "show", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
  { 
    "Janitors closet",
    "DESCRIPTION",
    {
      { 1, 1, "Sewers", "sewers", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Vents", "vents", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Lobby", "lobby", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
  { 
    "Bathroom",
    "DESCRIPTION",
    {
      { 1, 1, "Sewers", "sewers", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Vents", "vents", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Lobby", "lobby", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
  {
    "Fire exit",
    "DESCRIPTION",
    {
      { 0, 1, "Museum perimeter", "perimeter", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Lobby", "lobby", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 1, 1, "Show floor", "show", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
  { 
    "Show floor",
    "DESCRIPTION",
    {
      { 0, 1, "Diamond case", "diamond", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 0, 1, "Fire exit", "fire", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 0, 1, "Vents", "vents", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
      { 0, 1, "Lobby", "lobby", {
        0,
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      }},
    },
  },
};

// In order to "dynamically" resolve names by string, iterate over the scenes list and find by title. Could do the same for items, have helper functions getByName or getById

// When only one option is left, something along the lines of:
// "With no other options present, you XXXXX"

// Getting the diamond triggers the reverse sequence, potentially changing possible paths and interactions

