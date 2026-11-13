// All of the game items

typedef struct Item {
  char name[32];
  int roll; // Whether to check against roll or stats
} Item;

// Global item list, the id is the index
Item items[] = {
  { "Screwdriver", 1 },
  { "Lock pick", 1 },
  { "Rope", 1 },
  { "Glass cutter", 1 },
  { "Janitors outfit", 1 },
  { "Ladder", 1 },
};

