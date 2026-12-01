#include <REGX52.H>

sbit IIC_SCL=P2^1;
sbit IIC_SDA=P2^0;

void IIC_Start(){
    IIC_SDA=1;
    IIC_SCL=1;
    IIC_SDA=0;
    IIC_SCL=0;
}

void IIC_Stop(){
    IIC_SDA=0;
    IIC_SCL=1;
    IIC_SDA=1;
}

void IIC_SendByte(unsigned char Byte){
    unsigned char i;
    for(i=0;i<8;i++){
        IIC_SDA=Byte & (0x80>>i);  //  取出最高位
        IIC_SCL=1;
        IIC_SCL=0;
    }
}

unsigned char IIC_ReceiveByte(){
    unsigned char Byte=0X00,i;
    IIC_SDA=1;
    
    for(i=0;i<8;i++){
        IIC_SCL=1;
        if(IIC_SDA) Byte |= (0X80>>i);
        IIC_SCL=0;
    }
    
    return Byte;
}

void IIC_SendAck(bit Ack){
    IIC_SDA=Ack;
    IIC_SCL=1;
    IIC_SCL=0;
}

bit IIC_ReceiveAck(){
    bit Ack;
    IIC_SDA=1;
    IIC_SCL=1;
    Ack=IIC_SDA;
    IIC_SCL=0 ;

    return Ack;
}