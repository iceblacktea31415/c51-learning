#include <REGX52.H>

sbit LED_1=P2^0;
sbit LED_2=P2^1;

void delay(unsigned int t){
    while(t--);
}

void main(){
    unsigned char time;
    int i;
    LED_2=0;
    while(1){
        for(time=0;time<100;time++){
            for(i=0;i<10;i++){
                LED_1=0;
                delay(time);
                LED_1=1;
                delay(100-time);
            }
        }
        for(time=100;time>0;time--){
            for(i=0;i<10;i++){
                LED_1=0;
                delay(time);
                LED_1=1;
                delay(100-time);
            }
        }
    }
}