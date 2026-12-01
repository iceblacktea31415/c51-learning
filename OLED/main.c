#include <reg51.h>
#include <oled.h>

void main()
{
	OLED_Init();
	OLED_Clear();
	while(1)
	{
		//OLED_ShowChar(0,0,'H',16);
		//OLED_ShowNum(0,2,666,3,16);
		//OLED_ShowString(16,4,"3mins",16);
		//OLED_ShowCHinese(0,6,7);
		//OLED_ShowCHinese(24,6,8);
		OLED_ShowCHinese(4,0,9);
		OLED_ShowCHinese(4,2,10);
		OLED_ShowCHinese(4,4,7);
		OLED_ShowCHinese(4,6,8);
		OLED_ShowString(96,2,"0.96",16);
		OLED_ShowString(96,4,"OLED",16);
		OLED_DrawBMP(31, 0,95, 7,S);
	}
}