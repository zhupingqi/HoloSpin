#include "stm32h7xx_hal.h"
#include "usart.h"
#include "ble.h"
#include "led_driver.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "tim.h"

uint8_t rxBuffer[324] = {0};
uint8_t cmdBuffer[8] = {0};
uint32_t ble_init_pre;

void BLE_Receive_DMA_Start(BLE_DATA_TYPE type)
{
	//memset(rxBuffer,0,324);
	
	HAL_UART_DMAStop(&huart3);
	if(type == BLE_SHORT_DATA)
	{
		HAL_UART_Receive_DMA(&huart3, rxBuffer, 4);
	}
	
	if(type == BLE_LONG_DATA)
	{
		HAL_UART_Receive_DMA(&huart3, rxBuffer, 324);
	}
}

void BLE_Report(char *msg)
{
	HAL_UART_Transmit_DMA(&huart3,(uint8_t*)msg, strlen(msg));
}

void BLE_Receive()
{
	uint8_t cmd = rxBuffer[0];
	
	switch(cmd){
		case BLE_SetDataLong :{
			BLE_Receive_DMA_Start((BLE_DATA_TYPE)rxBuffer[1]);
			BLE_Report("OK");
			break;
		}
		case BLE_TransmitStart:{			
			HAL_NVIC_DisableIRQ(EXTI2_IRQn);
			HAL_TIM_Base_Stop_IT(&htim2);
			
			LED_Reset(rxBuffer);
			LED_Create_File((uint16_t)rxBuffer[1] << 8 | rxBuffer[2],rxBuffer[3]);
			BLE_Report("OK");	
			break;
		}
		case BLE_SetSlice:{
			LED_Set_Slice(rxBuffer[1],rxBuffer+4);
			BLE_Report("OK");
			break;
		}
		case BLE_SaveFrame:{
			LED_Save_Frame(rxBuffer[1]);
			BLE_Report("OK");
			break;
		}
		case BLE_TransmitStop:{
			HAL_NVIC_EnableIRQ(EXTI2_IRQn);
			HAL_TIM_Base_Start_IT(&htim2);
			LED_LoadFile("");
			BLE_Report("OK");			
			break;
		}
		case BLE_Ges_Left:{
			LED_SetSliceOffset(-10);
			BLE_Report("OK");
			break;
		}
		case BLE_Ges_Right:{
			LED_SetSliceOffset(10);
			BLE_Report("OK");
			break;
		}
		case BLE_Ges_Wave:{
			LED_Slice_Reset();
			BLE_Report("OK");
			break;
		}	
		case BLE_Ges_Up:{
			LED_Play_File(LED_PLAY_PRE);
			BLE_Report("OK");
			break;
		}	
		case BLE_Ges_Down:{
			LED_Play_File(LED_PLAY_NEXT);
			BLE_Report("OK");
			break;
		}	
		default:{
			HAL_UART_Transmit_DMA(&huart3,(uint8_t*)huart3.pRxBuffPtr, huart3.RxXferSize);
			break;
		}
	}
}

