#include <string.h>

#include "main.h"
#include "item.h"
#include "uart.h"

static int rd(int min, int max) {
  int num = rng();
  int result;
  asm volatile (
    "subs r1, %2, %1\n" // r1 = max - min
    "adds r1, r1, #1\n" // r1 = max - min + 1
    "udiv r2, %3, r1\n" // r2 = num / range
    "mls  r2, r2, r1, %3\n" // r2 = num - (quotient * range)
    "adds %0, r2, %1" // result = remainder + min
    : "=&r" (result)
    : "r" (min), "r" (max), "r" (num)
    : "r1", "r2", "cc"
  );
  return result;
}

static void genItems(void) {
  // Randomly generate unique items until ITEMLIMIT is reached
  for (int i = 0; i < ITEMLIMIT;) {
    int num = rd(STATCOUNT, STATCOUNT + ITEMCOUNT - 1); // Start at STATCOUNT so stats arent generated as items
    Item *item = &items[num];
    if (hasItem(item) == 0) continue;
    player.items[i] = item;
    i++;
  }
  return;
}

static void genStats(void) {
  for (int i = 0; i < STATCOUNT; i++) {
    int stat = rd(0, STATLIMIT);
    player.stats[i] = stat;
  }
  return;
}

void initPlayer(void) {
  genItems();
  genStats();
  return;
}

Item *getItem(char id[]) {
  // Count all items, including stats
  for (int i = 0; i < (STATCOUNT + ITEMCOUNT); i++) {
    if (strcmp(items[i].id, id) == 0) {
      return &items[i];
    }
  }
  return NULL;
}

// Returns 0 if the player has the item. 1 if not
int hasItem(Item *item) {
  for (int i = 0; i < ITEMLIMIT; i++) {
    Item *pItem = player.items[i];
    if (pItem == NULL) continue;
    if (strcmp(pItem->id, item->id) == 0) return 0;
  }
  return 1;
}

// Returns 0 if the check was successful. 1 if not
int checkItem(Item *item) {
  int result;
  if (item->roll == 0) {
    // Check against dice roll
    result = rd(0, 5);
  } else {
    // Check against player stat
    result = rd(0, player.stats[item->roll - 1]);
  }
  if (result >= game.difficulty) return 0;
  return 1;
}

// Remove an item from the player
void removeItem(Item *item) {
  for (int i = STATCOUNT; i < ITEMCOUNT; i++) {
    if (strcmp(items[i].name, item->name) == 0) {
      player.items[i] = NULL;
      break;
    }
  }
  return;
}

