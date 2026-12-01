#include <REGX52.H>
#include "LCD1602.h"
#include "AT24C02.h"
#include "delay.h"
#include "timer0.h"
#include "key.h"

unsigned char sec,min,hour,save_sec,save_min,save_hour;
bit time_run;

void main(){
    unsigned char key_num;
    Timer0_Init();
    LCD_Init();
    LCD_ShowString(1,1,"CLOCK:");
    LCD_ShowChar(2,3,':');
    LCD_ShowChar(2,6,':');
    while(1){
        key_num=Key_GetNum();
        LCD_ShowString(1,1,"CLOCK:");
        LCD_ShowNum(2,1,hour,2);
        LCD_ShowNum(2,4,min,2);
        LCD_ShowNum(2,7,sec,2);
        //记录计时器数据
        if( key_num==1 ){
            LCD_ShowString(1,7,"SAVING");
            DelayXms(500);
            AT24C02_WriteByte(0x00,hour);
            DelayXms(5);
            AT24C02_WriteByte(0x01,min);
            DelayXms(5);
            AT24C02_WriteByte(0x02,sec);
            DelayXms(5);
            LCD_ShowString(1,7,"      ");
        }
        if( key_num==2 ){
            save_hour=AT24C02_ReadByte(0x00);
            save_min=AT24C02_ReadByte(0x01);
            save_sec=AT24C02_ReadByte(0x02);
            LCD_ShowNum(2,1,save_hour,2);
            LCD_ShowNum(2,4,save_min,2);
            LCD_ShowNum(2,7,save_sec,2);
            LCD_ShowString(1,1,"SAVED TIME");
            DelayXms(1000);
            LCD_ShowString(1,1,"          ");
        }
    }
}



void timer0_routine()   interrupt 1     //触发定时器后的任务
{   
    static unsigned int timer0_cnt; //静态变量
    //重新赋初值
    TL0 = 0xA4;				//设置定时初始值
	TH0 = 0xFF;				//设置定时初始值
    timer0_cnt++;
    if(timer0_cnt>=10000){//计时一秒
        timer0_cnt=0;
        sec++;
        if(sec>=60){
            sec=0;
            min++;
        }
        if(min>=60){
            min=0;
            hour++;
        }
        if(hour>=24) hour=0;
    }
}