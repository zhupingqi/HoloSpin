#include "stdint.h"
#include "tim.h"
#include "ustick.h"

uint32_t Get_UsTick()
{
	return HAL_GetTick() * 1000 + TIM5->CNT;
}

