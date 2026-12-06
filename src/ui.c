#include <stdio.h>

#include "main.h"
#include "scene.h"
#include "item.h"
#include "uart.h"

static int stringToInt(char *str) {
  int result = 0;
  int i = 0;
  while (str[i] != '\0') {
    if ((str[i] < '0') || (str[i] > '9')) return -1; // If the character is not a digit
    result = result * 10 + (str[i] - '0'); // Calculate the integer
    i++;
  }
  return result;
}

int prompt(char prompt[], char text[], int max, int time) {
  char input[16];
  int op;
  send(prompt);
  send("\r\n");
  send(text);
  receive(input, sizeof(input));
  op = stringToInt(input);
  // If op is not between 0 and the max, then reprompt
  while (op > max || op < 0) {
    send("\r\nInvalid option. Try again: ");
    receive(input, sizeof(input));
    op = stringToInt(input);
  }
  sleepMS(time);
  return op;
}

// Text that should show separated, with a wait time
void header(char text[], int time) {
  send("\r\n");
  send(text);
  send("\r\n");
  sleepMS(time);
  return;
}

// Text that feeds a new line, with a wait time
void dialogue(char text[], int time) {
  send(text);
  send("\r\n");
  sleepMS(time);
  return;
}

void art(char text[], int time) {
  send("\r\n");
  send(text);
  send("\r\n");
  sleepMS(time);
  return;
}

void showScene(Scene *scene) {
  send("\r\n");
  send(scene->title);
  send("\r\n");
  sleepMS(2000);
  send("\r\n");
  send(scene->description);
  send("\r\n\r\n");
  sleepMS(5000);
  return;
}

void showOptions(Option *validOptions[], int len) {
  for (int i = 0; i < len; i++) {
    Option *option = validOptions[i];
    Item *item = getItem(option->item);
    char buf[128];
    snprintf(buf, sizeof(buf), "%d: %s (%s)\r\n", i, option->title, item->name);
    send(buf);
  }
  return;
}

void showPlayer() {
  char buf[64];
  send("\nYour items:\r\n");
  for (int i = 0; i < ITEMLIMIT; i++) {
    snprintf(buf, sizeof(buf), "%s\r\n", player.items[i]->name);
    send(buf);
  }
  send("\nYour stats:\r\n");
  snprintf(buf, sizeof(buf), "Strength: %d\r\n", player.stats[0]);
  send(buf);
  snprintf(buf, sizeof(buf), "Luck: %d\r\n", player.stats[1]);
  send(buf);
  snprintf(buf, sizeof(buf), "Charisma: %d\r\n", player.stats[2]);
  send(buf);
  sleepMS(3000);
  return;
}

