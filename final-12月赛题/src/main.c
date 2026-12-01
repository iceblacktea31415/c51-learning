//	12月赛题 主程序骨架
//	OLED 驱动：oled.c/h（字符、字符串、数字、汉字，汉字需先在 oledfont.h 加字模）

#include <regx52.h>
#include <oled.h>

void main(void)
{
	OLED_Init();					// 上电初始化
	OLED_Clear();					// 清屏

	OLED_ShowString(0, 0, "READY", 8);

	while (1)
	{
		// 主循环：按键扫描 / 页面状态机 / 只在内容变化时局部刷新
	}
}