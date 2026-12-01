#include<REGX52.H>
#include"timer0.h"
#include"key.h"
#include"LCD1602.h"

unsigned char cnt,compare,key_num,speed,step_cnt,breath;
bit breath_mode=1;

sbit MOTOR=P1^0;
sbit LED=P2^0;

void delay(unsigned int t){
    while(t--);
}

void main(){
    unsigned char time;
    int i;
    LED=0;
    Timer0_Init();
    LCD_Init();
    compare=50;
    LCD_ShowString(1,1,"SPEED:");
    while(1){
        //按键控制电机转速
        key_num=Key_GetNum();
        if(key_num==1){
            speed++;
            speed%=3;
            switch(speed){
                case 0: compare=0; break;
                case 1: compare=50; break;
                case 2: compare=100; break;
            }
        }
        LCD_ShowString(1,7,"  ");
        LCD_ShowNum(1,7,speed,1);
    }
}

void timer0_routine() interrupt 1
{
    TL0 = 0xA4;				//设置定时初始值
	TH0 = 0xFF;				//设置定时初始值
    cnt++;
    cnt%=100;
    if(cnt<compare){
        MOTOR=1;
    }
    else{
        MOTOR=0;
    }

    //呼吸灯
    if(cnt<breath){
        LED=0;
    }
    else{
        LED=1;
    }

    step_cnt++;
    if(step_cnt>=50){
        step_cnt=0;
        if(breath_mode){//渐亮
            breath++;
            if(breath>=100) breath_mode=0;
        }
        else{
            breath--;
            if(breath==0) breath_mode=1;
        }

    }
}