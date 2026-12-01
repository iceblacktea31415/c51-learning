#include <REGX52.H>
#include "delay.h"

bit run_flag;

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
	EA=1;				//开启总中断
	ES=1;				//开启串口中断
}

void send_Byte(unsigned char Byte){
    SBUF=Byte;  //发送
    while(TI==0);   //判断是否发送
    TI=0;
}

void main(){
	int i;
    Uart1_Init();
    while(1){
		if(run_flag){
			for(i=0;i<8;i++){
				P2 = ~(1 << i);
				DelayXms(500);
			}      
		}
    }

}

void UART_routine() interrupt 4
{	
	if(RI==1){	//接收中断
		if(SBUF==1){           
            run_flag = 1;                   
            send_Byte(SBUF);             
		}
		else if(SBUF==0){
			run_flag=0;                   
            P2=0xFF;                     
            send_Byte(SBUF);
		}

		RI=0;
	}
}