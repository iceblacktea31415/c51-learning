#include<REGX52.H>
#include<timer0.h>

void Timer0_Init(void){		//100微秒@11.0592MHz
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x01;			//设置定时器模式
	TL0 = 0xA4;				//设置定时初始值
	TH0 = 0xFF;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	ET0=1;					//允许定时器0中断
	EA=1;					//打开总中断
}
