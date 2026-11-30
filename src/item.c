#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "main.h"
#include "item.h"

int rd(int min, int max) {
  return min + (rand_r(&game.seed) % (max - min + 1));
}

Item getItem(char id[]) {
  Item item;
  for (int i = 0; i < ITEMCOUNT; i++) {
    item = items[i];
    if (strcmp(item.id, id) == 0) break;
  }
  return item;
}

// Returns 0 if the player has the item. 1 if not
int hasItem(Item item) {
  for (int i = 0; i < ITEMLIMIT; i++) {
    Item pItem = player.items[i];
    if (strcmp(pItem.id, item.id) == 0) return 0;
  }
  return 1;
}

// Returns 0 if the check was successful. 1 if not
int checkItem(Item item) {
  int result;
  if (item.roll != 0) {
    // Check against dice roll
    result = rd(1, 5);
  } else {
    // Check against player stat
    result = rd(0, player.stats[item.roll - 1]);
  }
  if (result >= game.difficulty) return 0;
  return 1;
}

void genItems() {
  int len = ITEMCOUNT - STATCOUNT;
  // Randomly generate unique items until ITEMLIMIT is reached
  for (int i = 0; i < ITEMLIMIT;) {
    int num = rd(STATCOUNT, len);
    Item item = items[num];
    if (hasItem(item) == 0) continue;
    player.items[i] = item;
    i++;
  }
  return;
}

void genStats() {
  for (int i = 0; i < STATCOUNT; i++) {
    int stat = rd(0, STATLIMIT);
    player.stats[i] = stat;
  }
  return;
}

void initItems() {
  genItems();
  genStats();
  return;
}

// Remove an item from the player
void removeItem(Item item) {
  // printf("[DEBUG] Remove item: %s\n", item.name);
  for (int i = STATCOUNT; i < ITEMCOUNT; i++) {
    if (strcmp(items[i].name, item.name) == 0) {
      items[i] = dummyItem;
      break;
    }
  }
  return;
}

