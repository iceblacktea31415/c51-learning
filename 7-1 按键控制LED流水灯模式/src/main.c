#include<regx52.h>
#include<INTRINS.H>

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

unsigned char LED_mode;

void main(){
    init_timer0();
    P2=0xFE;
    while(1){
        unsigned char key_num=key();
        if(key_num){
            if(key_num==1){
                LED_mode++;
                LED_mode%=2;
            }
        }
    }
}



void timer0_routine()   interrupt 1     //触发定时器后的任务
{   
    static unsigned int timer0_cnt; //静态变量
    //重新赋初值
    TH0=0xDC;   //定时器T0 的高位
    TL0=0X00;   //定时器T0 的低位
    timer0_cnt++;
    if(timer0_cnt>=100){//计时一秒
        timer0_cnt=0;
        if(LED_mode==0) P2=_crol_(P2,1); //循环左移
        else P2=_cror_(P2,1);           //循环右移
    }
    
}