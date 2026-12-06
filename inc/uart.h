#ifndef UART_H
#define UART_H

extern void Error_Handler();
extern void initHW();
extern void send(char text[]);
extern void receive(char *buf, int max);
extern void sleepMS(int time);

#endif
