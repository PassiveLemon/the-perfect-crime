#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "item.h"

int rd(int range) {
  return (rand_r(&game.seed) % (range + 1));
}

void removeItem(Item item) {
  // printf("[DEBUG] Remove item: %s\n", item.name);
  for (int i = 0; i < ITEMCOUNT; i++) {
    if (strcmp(items[i].name, item.name) == 0) {
      printf("%s is no longer available.\n", item.name);
      items[i] = dummyItem;
      break;
    }
  }
  return;
}

Item getItem(char id[]) {
  Item item;
  for (int i = 0; i < ITEMCOUNT; i++) {
    item = items[i];
    if (strcmp(item.id, id) == 0) break;
  }
  return item;
}

int hasItem(Item item) {
  for (int i = 0; i < ITEMLIMIT; i++) {
    Item pItem = player.items[i];
    if (strcmp(pItem.id, item.id) == 0) return 0;
  }
  return 1;
}

int checkItem(Item item) {
  if (item.roll == 0) {
    // Check against dice roll
    int roll = rd(5);
    if (roll > 2) return 0;
  } else {
    // Check against player stat
    if (player.stats[item.roll - 1] >= 1) return 0;
  }
  return 1;
}

Item genItem(int len) {
  int num = rd(len);
  Item item = items[num];
  return item;
}

void genItems() {
  int len = 0;
  for (int i = 0; i < ITEMCOUNT; i++) {
    Item item = items[i];
    if (strcmp(item.id, "") == 0) break;
    len++;
  }
  printf("\nYour items:\n");
  int i = 0;
  while (i < ITEMLIMIT) {
    Item item = genItem(len);
    if (hasItem(item) == 0) continue;
    player.items[i] = item;
    printf("%s\n", item.name);
    i++;
  }
  return;
}

void genStats() {
  for (int i = 0; i < STATLIMIT; i++) {
    int stat = rd(1);
    player.stats[i] = stat;
  }
  printf("\nYour stats:\n");
  printf("Stength: %d\n", player.stats[0]);
  printf("Intelligence: %d\n", player.stats[1]);
  printf("Dexterity: %d\n", player.stats[2]);
  return;
}

void initItems() {
  genItems();
  genStats();
  return;
}

