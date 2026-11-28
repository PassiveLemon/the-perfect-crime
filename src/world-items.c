#include "item.h"

Item dummyItem = { "", "", 0 };

Item stats[STATCOUNT] = {
  { "str", "Strength", 1 },
  { "int", "Intelligence", 2 },
  { "dex", "Dexterity", 3 },
};

Item items[ITEMCOUNT] = {
  { "screw", "Screwdriver", 0 },
  { "lockpick", "Lock pick", 0 },
  { "rope", "Rope", 0 },
  { "cutter", "Glass cutter", 0 },
  { "janitor", "Janitors outfit", 0 },
  { "ladder", "Ladder", 0 },
};

