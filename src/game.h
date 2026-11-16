typedef struct Item {
  char id[32]; // Short name for internal use
  char name[32]; // Displayed name of the item
  int roll; // Whether to check against roll (0) or stats (1-3)
} Item;

extern Item items[];
extern int ITEMCOUNT;

extern Item getItem(char id[]);
extern int hasItem(Item item);
extern int checkItem(Item item);
extern void initialize();

