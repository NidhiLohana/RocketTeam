/*
 * ws2812b_2020.c
 *
 *  Created on: Nov 29, 2026
 *      Author: ahaan
 */
#include "main.h"
#include "ws2812b_2020.h"

void get_times(uint8_t g, uint8_t r, uint8_t b, volatile uint32_t* tims, volatile uint8_t *ct, volatile _Bool* done)
{
	_Bool bits[24];
	*ct = 0;
	*done = 0;
	for(uint8_t i = 0; i<24; i++)
	{
		if(i < 8)
		{
			uint8_t check = ((g >> (7-i)) & 1);
			bits[i] = check;
		}
		else if(i < 16)
		{
			uint8_t check = ((r >> (15-i)) & 1);
			bits[i] = check;
		}
		else
		{
			uint8_t check = ((b >> (23-i)) & 1);
			bits[i] = check;
		}
	}

	uint32_t cur_tim = TIM2->CCR3;
	tims[0] = cur_tim + 20;

	if(bits[0])
	{
		tims[1] = tims[0] + 16;
	}
	else
	{
		tims[1] = tims[0] + 6;
	}

	for(uint8_t i = 1; i<24; i++)
	{
		if(bits[i])
		{
			tims[2*i] = tims[2*(i-1)] + 22;
			tims[2*i + 1] = tims[2*i] + 16;
		}
		else
		{
			tims[2*i] = tims[2*(i-1)] + 22;
			tims[2*i + 1] = tims[2*i] + 6;
		}
	}
	tims[48] = tims[47] + 6000;
	tims[49] = tims[48] + 20;
}


