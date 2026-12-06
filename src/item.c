#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "item.h"
#include "uart.h"

RNG_HandleTypeDef hrng;
uint32_t seed;

//int rd(int min, int max) {
//  return min + (rand_r(&game.seed) % (max - min + 1));
//}

__attribute__ ((naked)) int rd(int min, int max) {
  HAL_RNG_GenerateRandomNumber(&hrng, &seed);
  asm volatile(
    "\n\t"
	"\n\t"
	"\n\t"
  );
  return seed;
}

int rd(int min, int max) {
  HAL_RNG_GenerateRandomNumber(&hrng, &seed);
  return seed;
}

Item *getItem(char id[]) {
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

void genItems() {
  // Randomly generate unique items until ITEMLIMIT is reached
  for (int i = 0; i < ITEMLIMIT;) {
    int num = rd(STATCOUNT, STATCOUNT + ITEMCOUNT - 1);
    Item *item = &items[num];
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

void initPlayer() {
  hrng.Instance = RNG;
  if (HAL_RNG_Init(&hrng) != HAL_OK) Error_Handler();
  genItems();
  genStats();
  return;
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

