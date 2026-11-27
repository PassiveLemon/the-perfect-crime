#ifndef ITEM_H
#define ITEM_H

typedef struct Item {
  char id[32]; // Short name for internal use
  char name[32]; // Displayed name of the item
  int roll; // Whether to check against roll (0) or stats (1-3)
} Item;

#define ITEMCOUNT 32
#define STATCOUNT 3

extern Item items[];
extern Item stats[];
extern Item dummyItem;

extern void removeItem(Item item);
extern Item getItem(char id[]);
extern int hasItem(Item item);
extern int checkItem(Item item);

extern void initItems();

#endif

