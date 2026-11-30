#include "item.h"

Item dummyItem = { "", "", 0 };

Item items[STATCOUNT+ITEMCOUNT] = {
  // Stats as "items" to reuse logic
  { "str", "Strength", 1 },
  { "lck", "Luck", 2 },
  { "chr", "Charisma", 3 },
  // Actual items
  { "screw", "Screwdriver", 0 },
  { "lockpick", "Lock pick", 0 },
  { "rope", "Rope", 0 },
  { "glass", "Glass cutter", 0 },
  { "uniform", "Maintenance uniform", 0 },
  { "ladder", "Ladder", 0 },
  { "keycard", "Badge keycard", 0 },
  { "crowbar", "Crowbar", 0 },
};

