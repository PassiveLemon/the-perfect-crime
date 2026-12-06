#ifndef UI_H
#define UI_H

#include "scene.h"

extern void initUI();
extern int prompt(char prompt[], char text[], int max, int time);
extern void header(char text[], int time);
extern void dialogue(char text[], int time);
extern void art(char text[], int time);
extern void showScene(Scene *scene);
extern void showOptions(Option *validOptions[], int len);
extern void showPlayer();

extern char welcome[];
extern char intro[];
extern char title[];
extern char diamondArt[];
extern char diamond[];
extern char victoryArt[];
extern char victory[];

#endif

