#ifndef MAIN_H
#define MAIN_H

#include "item.h"

#include "stm32l4xx_hal.h"

#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define LD2_Pin GPIO_PIN_5
#define LD2_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define SWO_Pin GPIO_PIN_3
#define SWO_GPIO_Port GPIOB

typedef struct Player {
  int stats[STATCOUNT];
  Item *items[ITEMLIMIT];
} Player;

typedef struct Game {
  unsigned int seed;
  int direction; // Whether entering (0) or exiting (1)
  int difficulty; // The difficulty of checks (Higher -> Less likely to pass)
  int softlock; // If the player nav gets stuck in a loop
  char scene[16]; // Player's current scene (id)
  char prevScene[16]; // Players previous scene to try and recover from a softlock
} Game;

extern Game game;
extern Player player;

#endif

