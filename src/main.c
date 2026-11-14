#include <stdio.h>

#include "main.h"
#include "scene.h"

Game game = { 0, "perimeter" };

int main() {
  printf("Welcome to the perfect crime...\n\n");
  printf("Press any key to begin ");
  scanf("begin");
  stage();
  printf("You managed to escape with the diamond");
  return 0;
}

