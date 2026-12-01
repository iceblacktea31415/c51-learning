#include<regx52.h>
#include<INTRINS.H>
#include "LCD1602.h"

unsigned char sec,min,hour;
bit time_run;
unsigned char mode;


void DelayXms(unsigned x)	//@11.0592MHz
{
	unsigned char data i, j;

    while(x--){
       _nop_();
        i = 2;
        j = 199;
        do
        {
            while (--j);
        } while (--i);
    }
}

unsigned char key(){
    unsigned char key_number=0;
    if(P3_1==0){
        DelayXms(10);
        while(P3_1==0);
        DelayXms(10);
        key_number=1;
    }
    if(P3_0==0){
        DelayXms(10);
        while(P3_0==0);
        DelayXms(10);
        key_number=2;
    }
    if(P3_2==0){
        DelayXms(10);
        while(P3_2==0);
        DelayXms(10);
        key_number=3;
    }
    if(P3_3==0){
        DelayXms(10);
        while(P3_3==0);
        DelayXms(10);
        key_number=4;
    }

    return key_number;
}

void init_timer0(){
    //TMOD为不可位寻址，只能整体赋值
    //配置第四位 GATE=0,不受外部中断源信号影响，C/T=0，定时模式，M1=0,M0=1，工作方式1 
    TMOD=TMOD&0xF0; //低四位清零，高四位不变
    TMOD=TMOD|0x01; //最低位置一，高四位不变

    //TCON为可位寻址且各位在头文件中已定义
    TF0=0;      //溢出中断请求标志位,初始化清零
    TR0=1;      //控制定时器开启
    
    //定时10ms，给TH0与TL0赋初值
    //一个计数t≈1.085us,C=10ms/t=9216,N=65536-C=0XDC00
    TH0=0xDC;   //定时器T0 的高位
    TL0=0X00;   //定时器T0 的低位

    //配置中断
    EA=1;       //打开总中断
    ET0=1;      //打开定时器0中断允许
    PT0=0;      //T0设为低优先级（默认，可省）
}

void main(){
    unsigned char key_num;
    init_timer0();
    DelayXms(50);                            // 上电后等 LCD 稳定（>40ms）
    LCD_Init();
    LCD_ShowString(1,1,"CLOCK:");
    LCD_ShowChar(2,3,':');
    LCD_ShowChar(2,6,':');
    while(1){
        key_num=key();
        if( key_num==1 ){//key1控制 计时/倒计时 的 开启/暂停
            if( time_run==1 ){
                time_run=0;
                LCD_ShowString(1,7,"     ");
                LCD_ShowString(1,7,"PAUSE");
            } 
            
            else{
                time_run=1;
                LCD_ShowString(1,7,"     ");
                LCD_ShowString(1,7,"RUN");
            }
        }
        if( key_num==2 ){//切换模式
            if(mode==0){//切换到倒计时模式
                mode=1;
                hour=0; 
                min=1; 
                sec=0;  // 倒计时初值：1 分钟
                time_run=0;
                LCD_ShowString(1,1,"COUNT:");
            }
            else if(mode==1){//切换到正计时模式
                mode=0;
                hour=0; 
                min=0; 
                sec=0;
                time_run=0;
                LCD_ShowString(1,1,"CLOCK:");
            }
        }
        LCD_ShowNum(2,1,hour,2);
        LCD_ShowNum(2,4,min,2);
        LCD_ShowNum(2,7,sec,2);
        
    }
}



void timer0_routine()   interrupt 1     //触发定时器后的任务
{   
    static unsigned int timer0_cnt; //静态变量
    //重新赋初值
    TH0=0xDC;   //定时器T0 的高位
    TL0=0X00;   //定时器T0 的低位
    if( time_run ){
        timer0_cnt++;
        if(timer0_cnt>=100){//计时一秒
            timer0_cnt=0;
            if(mode==0){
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
            else if( mode==1 ){
                if(sec>0){ 
                    sec--; 
                }
                else if(min>0){ 
                    min--; 
                    sec=59; 
                }
                else if(hour>0){ 
                    hour--; 
                    min=59; 
                    sec=59; 
                }
                else time_run=0;
            }
            
        }
    }
    
}