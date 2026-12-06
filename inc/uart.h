#ifndef UART_H
#define UART_H

extern void Error_Handler(void);
extern void initHW(void);
extern void send(char *text);
extern void receive(char *buf, int max);
extern void sleepMS(int time);
extern int rng(void);

#endif
