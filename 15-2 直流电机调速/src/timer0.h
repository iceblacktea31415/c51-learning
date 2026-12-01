#ifndef TIMER0_H
#define TIMER0_H

/*
 * 定时器0：方式1（16 位定时），每 100us 溢出一次 @11.0592MHz
 * 注意：方式1不支持自动重装，中断里必须重新写 TH0/TL0。
 */
void Timer0_Init(void);

#endif