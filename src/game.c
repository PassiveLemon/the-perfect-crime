#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

int rd(int end) {
  return rand_r(&game.seed) % (end + 1);
}

int hasItem(char id[32]) {
  for (int i = 0; i < 3; i++) {
    Item item = player.items[i];
    if (strcmp(id, item.id) == 0) return 0;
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
  for (int i = 0; i < 32; i++) {
    Item item = items[i];
    if (strcmp(item.id, "") == 0) break;
    len++;
  }
  printf("\nYour items:\n");
  int i = 0;
  while (i < 3) {
    Item item = genItem(len);
    if (hasItem(item.id) == 0) continue;
    player.items[i] = item;
    printf("%s\n", item.name);
    i++;
  }
  return;
}

void genStats() {
  for (int i = 0; i < 3; i++) {
    int stat = rd(3);
    player.stats[i] = stat;
  }
  printf("\nYour stats:\n");
  printf("Stength: %d\n", player.stats[0]);
  printf("Intelligence: %d\n", player.stats[1]);
  printf("Dexterity: %d\n", player.stats[2]);
  return;
}

void generate() {
  genItems();
  genStats();
  return;
}

