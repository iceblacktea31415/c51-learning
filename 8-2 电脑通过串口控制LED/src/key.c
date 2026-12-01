/* Key.c */
#include <REGX52.H>
#include "delay.h"
#include "key.h"

unsigned char Key_GetNum()
{
	unsigned char KeyNum = 0;

	if (P3_1 == 0)
	{
		DelayXms(10);
		if (P3_1 == 0)
		{
			while (P3_1 == 0);
			DelayXms(10);
			KeyNum = 1;
		}
	}
	if (P3_0 == 0)
	{
		DelayXms(10);
		if (P3_0 == 0)
		{
			while (P3_0 == 0);
			DelayXms(10);
			KeyNum = 2;
		}
	}

	return KeyNum;
}