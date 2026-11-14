typedef struct Item {
  char id[32]; // Short name for internal use
  char name[32]; // Displayed name of the item
  int roll; // Whether to check against roll or stats
} Item;

extern Item items[];
extern int hasItem(char id[32]);
extern void generate();

