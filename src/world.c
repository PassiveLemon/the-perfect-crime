#include "scene.h"

char start[] = "Welcome to the perfect crime... PLACEHOLDER";
char finish[] = "You managed to escape with the diamond, PLACEHOLDER";

Scene scenes[8] = {
  { 
    "perimeter",
    "Museum perimeter",
    "DESCRIPTION",
    {
      { 1, 1, 0, "Sewers", "sewer",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Vents", "vents",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Lobby", "lobby",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
  {
    "sewer",
    "Sewer",
    "You enter the sewers. It is dark, damp, and smelly. In the faint lighting through the grate, you can see PLACEHOLDER",
    {
      { 0, 1, 0, "Museum perimeter", "perimeter",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Bathroom", "bathroom",
        "Using your screwdriver, you slowly and quietly unscrew the vent, somehow from inside the vent! Anyways... PLACEHOLDER",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Janitors closet", "closet",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
  {
    "vents",
    "Vents",
    "DESCRIPTION",
    {
      { 0, 1, 0, "Museum perimeter", "perimeter",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Janitors closet", "closet",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Bathroom", "bathroom",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Show floor", "show",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
  {
    "lobby",
    "Lobby",
    "DESCRIPTION",
    {
      { 0, 1, 0, "Museum perimeter", "perimeter"
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Janitors closet", "closet"
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Bathroom", "bathroom"
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Show floor", "show"
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
  {
    "closet",
    "Janitors closet",
    "DESCRIPTION",
    {
      { 1, 1, 0, "Sewers", "sewers",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Vents", "vents",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Lobby", "lobby",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
  {
    "bathroom",
    "Bathroom",
    "DESCRIPTION",
    {
      { 1, 1, 0, "Sewers", "sewers",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Vents", "vents",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Lobby", "lobby",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
  {
    "fire",
    "Fire exit",
    "DESCRIPTION",
    {
      { 0, 1, 0, "Museum perimeter", "perimeter",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Lobby", "lobby",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 1, 1, 0, "Show floor", "show",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
  {
    "floor",
    "Show floor",
    "DESCRIPTION",
    {
      { 0, 1, 0, "Diamond case", "diamond",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 0, 1, 0, "Fire exit", "fire",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 0, 1, 0, "Vents", "vents",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
      { 0, 1, 0, "Lobby", "lobby",
        "FORWARDDIALOGUE",
        "REVERSEDIALOGUE",
      },
    },
  },
};

// In order to "dynamically" resolve names by string, iterate over the scenes list and find by title. Could do the same for items, have helper functions getByName or getById

// When only one option is left, something along the lines of:
// "With no other options present, you XXXXX"

// Getting the diamond triggers the reverse sequence, potentially changing possible paths and interactions

