#ifndef __OLED_H
#define __OLED_H

#include <regx52.h>			// 51 通用寄存器（与 main.c 用同一个头文件）

#define u8  unsigned char
#define u32 unsigned int

#define OLED_CMD   0		// 写命令
#define OLED_DATA  1		// 写数据

sbit OLED_SCL  = P2^1;		// OLED SCLK / SCL
sbit OLED_SDIN = P2^0;		// OLED SDA

#define OLED_SCLK_Clr()  OLED_SCL = 0
#define OLED_SCLK_Set()  OLED_SCL = 1
#define OLED_SDIN_Clr()  OLED_SDIN = 0
#define OLED_SDIN_Set()  OLED_SDIN = 1

#define Max_Column	128		// OLED 横向 128 列

/* ---------------- 对外接口 ---------------- */
void OLED_WR_Byte(u8 dat, u8 cmd);		// cmd: OLED_CMD / OLED_DATA
void OLED_Init(void);					// 上电初始化
void OLED_Clear(void);					// 清屏
void OLED_On(void);						// 整屏点亮（自检用：能亮说明 I2C 通了）
void OLED_Set_Pos(u8 x, u8 y);			// 定位：x=0~127 列，y=0~7 页
void OLED_ShowChar(u8 x, u8 y, u8 chr, u8 Char_Size);		// 字符，8:6*8 / 16:8*16
void OLED_ShowNum(u8 x, u8 y, u32 num, u8 len, u8 size);	// 数字
void OLED_ShowString(u8 x, u8 y, u8 *p, u8 Char_Size);		// 字符串
void OLED_ShowCHinese(u8 x, u8 y, u8 no);					// 16*16 汉字，no = Hzk 表里的序号（从 0 开始）

#endif