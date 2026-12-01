#include <REGX52.H>
#include "IIC.h"

#define AT24C02_ADDRESS 0xA0

void AT24C02_WriteByte(unsigned char Address,unsigned char Data){
    IIC_Start();
    IIC_SendByte(AT24C02_ADDRESS);
    IIC_ReceiveAck();
    IIC_SendByte(Address);
    IIC_ReceiveAck();
    IIC_SendByte(Data);
    IIC_ReceiveAck();
    IIC_Stop();
}

unsigned char AT24C02_ReadByte(unsigned char Address){
    unsigned char Data;
    IIC_Start();
    IIC_SendByte(AT24C02_ADDRESS);
    IIC_ReceiveAck();
    IIC_SendByte(Address);
    IIC_ReceiveAck();
    IIC_Start();
    IIC_SendByte(AT24C02_ADDRESS | 0x01);   //前七位表示地址，最后一位表示读/写
    IIC_ReceiveAck();
    Data=IIC_ReceiveByte();
    IIC_SendAck(1);
    IIC_Stop();

    return Data;
}