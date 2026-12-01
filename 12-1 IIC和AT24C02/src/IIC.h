#ifndef IIC_H
#define IIC_H

void IIC_Start();
void IIC_Stop();
void IIC_SendByte(unsigned char Byte);
unsigned char IIC_ReceiveByte();
void IIC_SendAck(bit Ack);
bit IIC_ReceiveAck();

#endif