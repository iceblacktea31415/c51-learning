#include <REGX52.H>
#include "delay.h"

void Uart1_Init(void)	//4800bps@11.0592MHz
{
	PCON &= 0x7F;		//波特率不倍速
	SCON = 0x50;		//8位数据,可变波特率
	//AUXR &= 0xBF;		//定时器时钟12T模式
	//AUXR &= 0xFE;		//串口1选择定时器1为波特率发生器
	TMOD &= 0x0F;		//设置定时器模式
	TMOD |= 0x20;		//设置定时器模式
	TL1 = 0xFA;			//设置定时初始值
	TH1 = 0xFA;			//设置定时重载值
	ET1 = 0;			//禁止定时器中断
	TR1 = 1;			//定时器1开始计时
}

void send_Byte(unsigned char Byte){
    SBUF=Byte;  //发送
    while(TI==0);   //判断是否发送
    TI=0;
}

void main(){
    Uart1_Init();
    send_Byte(11);
    while(1){

    }

}