#ifndef ITEM_H
#define ITEM_H

typedef struct Item {
  char id[32]; // Short name for internal use
  char name[32]; // Displayed name of the item
  int roll; // Whether to check against roll (0) or stats (1+)
} Item;

#define ITEMCOUNT 8
#define ITEMLIMIT 4

#define STATCOUNT 3
#define STATLIMIT 4

extern Item items[];

extern Item *getItem(char id[]);
extern int hasItem(Item *item);
extern int checkItem(Item *item);

extern void initPlayer();
extern void removeItem(Item *item);

extern int rd(int min, int max); // REMOVE

#endif

