#include <oled.h>
#include <oledfont.h>

#define OLED_ADDR 0x78			// I2C 从机地址（少数模块是 0x7A，改这里即可）

/* ============ 软件 I2C：只在本文件内使用 ============ */

static void IIC_Start(void)
{
	OLED_SCLK_Set();
	OLED_SDIN_Set();
	OLED_SDIN_Clr();
	OLED_SCLK_Clr();
}

static void IIC_Stop(void)
{
	OLED_SCLK_Set();
	OLED_SDIN_Clr();
	OLED_SDIN_Set();
}

/* 补第 9 个时钟（本驱动不检测从机应答，够 SSD1306 用） */
static void IIC_Wait_Ack(void)
{
	OLED_SCLK_Set();
	OLED_SCLK_Clr();
}

static void Write_IIC_Byte(u8 dat)
{
	u8 i;
	OLED_SCLK_Clr();
	for (i = 0; i < 8; i++)
	{
		if (dat & 0x80)
		{
			OLED_SDIN_Set();
		}
		else
		{
			OLED_SDIN_Clr();
		}
		dat <<= 1;
		OLED_SCLK_Set();
		OLED_SCLK_Clr();
	}
}

static void Write_IIC_Command(u8 cmd)
{
	IIC_Start();
	Write_IIC_Byte(OLED_ADDR);
	IIC_Wait_Ack();
	Write_IIC_Byte(0x00);			// 控制字节：接下来是命令
	IIC_Wait_Ack();
	Write_IIC_Byte(cmd);
	IIC_Wait_Ack();
	IIC_Stop();
}

static void Write_IIC_Data(u8 dat)
{
	IIC_Start();
	Write_IIC_Byte(OLED_ADDR);
	IIC_Wait_Ack();
	Write_IIC_Byte(0x40);			// 控制字节：接下来是数据
	IIC_Wait_Ack();
	Write_IIC_Byte(dat);
	IIC_Wait_Ack();
	IIC_Stop();
}

/* ============ 对外接口 ============ */

void OLED_WR_Byte(u8 dat, u8 cmd)
{
	if (cmd)
	{
		Write_IIC_Data(dat);
	}
	else
	{
		Write_IIC_Command(dat);
	}
}

void OLED_Set_Pos(u8 x, u8 y)
{
	OLED_WR_Byte(0xB0 + y, OLED_CMD);					// 页地址
	OLED_WR_Byte(((x & 0xF0) >> 4) | 0x10, OLED_CMD);	// 列高 4 位
	OLED_WR_Byte(x & 0x0F, OLED_CMD);					// 列低 4 位
}

void OLED_Clear(void)
{
	u8 i, n;
	for (i = 0; i < 8; i++)
	{
		OLED_Set_Pos(0, i);
		for (n = 0; n < 128; n++)
		{
			OLED_WR_Byte(0x00, OLED_DATA);
		}
	}
}

void OLED_On(void)
{
	u8 i, n;
	for (i = 0; i < 8; i++)
	{
		OLED_Set_Pos(0, i);
		for (n = 0; n < 128; n++)
		{
			OLED_WR_Byte(0xFF, OLED_DATA);
		}
	}
}

void OLED_ShowChar(u8 x, u8 y, u8 chr, u8 Char_Size)
{
	u8 c = 0, i = 0;
	c = chr - ' ';
	if (x > Max_Column - 1)
	{
		x = 0;
		y = y + 2;
	}
	if (Char_Size == 16)
	{
		OLED_Set_Pos(x, y);
		for (i = 0; i < 8; i++)
		{
			OLED_WR_Byte(F8X16[c * 16 + i], OLED_DATA);
		}
		OLED_Set_Pos(x, y + 1);
		for (i = 0; i < 8; i++)
		{
			OLED_WR_Byte(F8X16[c * 16 + i + 8], OLED_DATA);
		}
	}
	else
	{
		OLED_Set_Pos(x, y);
		for (i = 0; i < 6; i++)
		{
			OLED_WR_Byte(F6x8[c][i], OLED_DATA);
		}
	}
}

static u32 oled_pow(u8 m, u8 n)
{
	u32 result = 1;
	while (n--)
	{
		result *= m;
	}
	return result;
}

void OLED_ShowNum(u8 x, u8 y, u32 num, u8 len, u8 size)
{
	u8 t, temp;
	u8 enshow = 0;
	for (t = 0; t < len; t++)
	{
		temp = (num / oled_pow(10, len - t - 1)) % 10;
		if (enshow == 0 && t < (len - 1))
		{
			if (temp == 0)
			{
				/* 6*8 字符宽 6 像素，用 size/2 会重叠，这里多让 2 像素 */
				if (size == 8)
				{
					OLED_ShowChar(x + (size / 2 + 2) * t, y, ' ', size);
				}
				else if (size == 16)
				{
					OLED_ShowChar(x + (size / 2) * t, y, ' ', size);
				}
				continue;
			}
			else
			{
				enshow = 1;
			}
		}
		if (size == 8)
		{
			OLED_ShowChar(x + (size / 2 + 2) * t, y, temp + '0', size);
		}
		else if (size == 16)
		{
			OLED_ShowChar(x + (size / 2) * t, y, temp + '0', size);
		}
	}
}

void OLED_ShowString(u8 x, u8 y, u8 *chr, u8 Char_Size)
{
	u8 j = 0;
	while (chr[j] != '\0')
	{
		OLED_ShowChar(x, y, chr[j], Char_Size);
		x += 8;
		if (x > 120)
		{
			x = 0;
			y += 2;
		}
		j++;
	}
}

void OLED_ShowCHinese(u8 x, u8 y, u8 no)
{
	u8 t;
	if (no >= HZK_NUM)			// 序号越界直接返回，防止读到表外数据
	{
		return;
	}
	OLED_Set_Pos(x, y);			// 上半部分：第 0~7 行
	for (t = 0; t < 16; t++)
	{
		OLED_WR_Byte(Hzk[2 * no][t], OLED_DATA);
	}
	OLED_Set_Pos(x, y + 1);		// 下半部分：第 8~15 行
	for (t = 0; t < 16; t++)
	{
		OLED_WR_Byte(Hzk[2 * no + 1][t], OLED_DATA);
	}
}

void OLED_Init(void)
{
	OLED_WR_Byte(0xAE, OLED_CMD);		// 关显示
	OLED_WR_Byte(0x00, OLED_CMD);		// 列低地址
	OLED_WR_Byte(0x10, OLED_CMD);		// 列高地址
	OLED_WR_Byte(0x40, OLED_CMD);		// 起始行
	OLED_WR_Byte(0xB0, OLED_CMD);		// 页地址
	OLED_WR_Byte(0x81, OLED_CMD);		// 对比度
	OLED_WR_Byte(0xFF, OLED_CMD);
	OLED_WR_Byte(0xA1, OLED_CMD);		// 左右方向
	OLED_WR_Byte(0xA6, OLED_CMD);		// 正常显示（非反白）
	OLED_WR_Byte(0xA8, OLED_CMD);		// 多路复用比
	OLED_WR_Byte(0x3F, OLED_CMD);
	OLED_WR_Byte(0xC8, OLED_CMD);		// 上下方向
	OLED_WR_Byte(0xD3, OLED_CMD);		// 显示偏移
	OLED_WR_Byte(0x00, OLED_CMD);
	OLED_WR_Byte(0xD5, OLED_CMD);		// 时钟分频
	OLED_WR_Byte(0x80, OLED_CMD);
	OLED_WR_Byte(0xD8, OLED_CMD);		// 区域颜色模式
	OLED_WR_Byte(0x05, OLED_CMD);
	OLED_WR_Byte(0xD9, OLED_CMD);		// 预充电周期
	OLED_WR_Byte(0xF1, OLED_CMD);
	OLED_WR_Byte(0xDA, OLED_CMD);		// COM 引脚配置
	OLED_WR_Byte(0x12, OLED_CMD);
	OLED_WR_Byte(0xDB, OLED_CMD);		// VCOMH
	OLED_WR_Byte(0x30, OLED_CMD);
	OLED_WR_Byte(0x8D, OLED_CMD);		// 电荷泵
	OLED_WR_Byte(0x14, OLED_CMD);
	OLED_WR_Byte(0xAF, OLED_CMD);		// 开显示
}