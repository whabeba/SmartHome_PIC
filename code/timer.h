#ifndef TIMER_H
#define TIMER_H

void Timer_Init(void);
void Timer_DelayMs(unsigned int ms);
unsigned char Timer_Check_Tick(void);
void Timer_Update(void);

#endif
