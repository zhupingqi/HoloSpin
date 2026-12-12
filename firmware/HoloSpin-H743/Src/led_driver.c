#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "led_driver.h"
#include "gpio.h"
#include "ble.h"
#include "tim.h"
#include "usart.h"
#include "fatfs.h"
#include "rng.h"
#include "ustick.h"
#include "fmc.h"
#include "sd_diskio.h"

int16_t slice_offset = 0;
uint8_t total_slices = 200;
uint8_t current_slice = 0;
uint8_t max_slice = 199;
uint32_t slice_delay;
uint32_t row_scan_delay;
int16_t current_slice_pos;

uint32_t hall_pre;
uint32_t hall_now;
uint32_t hall_ticks;
uint8_t hall_count;
uint8_t max_hall_count;
uint32_t hall_total_slices;

uint16_t current_frame = 0;
uint16_t max_frames = 1;

uint32_t file_index = 0;
uint8_t change = 0;
uint8_t file_changing = 0;

//uint8_t frameData[320*200];

FATFS fs;

#define Bank5_SDRAM_ADDR    ((uint32_t)(0xC0000000))

void LED_Init(uint8_t slices)
{
	total_slices = slices;
	max_slice = slices - 1;
	current_slice = 0;
	
	slice_delay = 500;
	row_scan_delay = (uint32_t)(slice_delay / 8);
	
	max_hall_count = 200;
	hall_pre = Get_UsTick();
}	

DSTATUS LED_CheckDiskStatus()
{
	DSTATUS fr = disk_status(0);
	
	if(fr == RES_ERROR)
	{
		SDMMC1->POWER&=~(3<<0);
		MX_FATFS_Init();
		
		LED_FileSys_Init();
		fr = disk_status(0);
	}
	
	return fr;
}
	
void LED_FileSys_Init()
{
	FRESULT fr = f_mount(&fs, _T(""), 1);
	
	if(fr == FR_NO_FILESYSTEM)
	{
		BYTE work[512];
		fr = f_mkfs("", FM_ANY, 0, work, sizeof work);
	}
}	

void LED_LoadFile(char *path)
{	
	memset((uint8_t*)Bank5_SDRAM_ADDR,0xFF,32*1024*1024);
	
	DSTATUS fr = LED_CheckDiskStatus();
	
	if(fr == 0)
	{	
		UINT br;
		
		char* b = path;
		if(strlen(b) == 0)
		{
			uint16_t count = Get_File_Count("0:/");
			file_index = Rand(0,count-1);
			b = LED_GetFileName(file_index);
		}
		
		if(strlen(b) > 0)
		{		
			FIL fsrc;
			fr = f_open(&fsrc, b, FA_OPEN_EXISTING | FA_READ);
			if(fr == FR_OK)
			{			
				uint32_t size = f_size(&fsrc);
					if(size >= 64004)
					{					
						BYTE d0;
						BYTE d1;
						
						fr = f_lseek(&fsrc,0);
						fr = f_read(&fsrc,&d0,1,&br);
						fr = f_lseek(&fsrc,1);
						fr = f_read(&fsrc,&d1,1,&br);
						fr = f_lseek(&fsrc,2);
						fr = f_read(&fsrc,&total_slices,1,&br);
						
						max_frames = (uint16_t)(d0) << 8 | d1;
						max_slice = total_slices - 1;
						hall_total_slices = total_slices * max_hall_count;
						
						UINT br;
										
						f_lseek(&fsrc,4);
						for(uint16_t i = 0;i < max_frames;i++)
						{									
								for(uint8_t j =0;j < 200;j++)
								{
									uint32_t addr = 64000 * i + j * 320;
									f_lseek(&fsrc,addr + 4);
									f_read(&fsrc,(uint8_t*)(Bank5_SDRAM_ADDR + addr),320,&br);
								}
						}
												
						current_frame = 0;
						current_slice = 199;
						slice_offset = 0;	
				}
			}
			fr = f_close(&fsrc);
		}
	}
}

uint32_t Get_File_Count(char* path)
{	
  DIR dir;
	FILINFO fno;
	uint32_t count = 0;
	
	DSTATUS fr = LED_CheckDiskStatus();
	
	if (fr == 0) {	
		fr = f_opendir(&dir, path);
		if (fr == FR_OK) {
			 for (;;) {
						fr = f_readdir(&dir, &fno);
						if (fr != FR_OK || fno.fname[0] == 0) 
							break;
						
						if (fno.fattrib & AM_DIR) {           
						} else {
								count++;
						}
				}
			 
				f_closedir(&dir);
		}
	}
	
	return count;
}

char* LED_GetFileName(uint32_t index)
{
  DIR dir;
	FILINFO fno;
	char *fn;
	uint16_t count = 0;
	
	DSTATUS fr = LED_CheckDiskStatus();
	if (fr == 0) {	
		fr = f_opendir(&dir, "0:/");
		if (fr == FR_OK) {				
			for (;;) {
					fr = f_readdir(&dir, &fno);
					if (fr != FR_OK || fno.fname[0] == 0) 
						break;
					if (fno.fattrib & AM_DIR) {
					} else {
							if(count == index){
								fn = fno.fname;
								break;
							}
							
							count++;	
					}
			}
					
			f_closedir(&dir);
		}
	}
	
	return fn;
}

void SDRAM_WriteBuffer(uint8_t *pBuffer,uint32_t WriteAddr,uint32_t n)
{
	for(;n!=0;n--)
	{
		*(uint8_t*)(Bank5_SDRAM_ADDR+WriteAddr)=*pBuffer;
		WriteAddr++;
		pBuffer++;
	}
}

void SDRAM_ReadBuffer(uint8_t *pBuffer,uint32_t ReadAddr,uint32_t n)
{
	for(;n!=0;n--)
	{
		*pBuffer++=*(uint8_t*)(Bank5_SDRAM_ADDR+ReadAddr);
		ReadAddr++;
	}
}

uint32_t Rand(int X,int Y)
{
    int temp;
    if(X>Y)
    {
        temp=X;
        X=Y;
        Y=temp;
    }
		
		uint32_t random_num;
		HAL_RNG_GenerateRandomNumber(&hrng,&random_num);
		
    return random_num%(Y-X+1)+X; 
}

//同时写入8位数据至BSRR寄存器
void LED_Transmit_BSRR(uint8_t d)
{
	HAL_GPIO_WritePin(GPIOH,LED_CLK_Pin,GPIO_PIN_RESET);
	GPIOI->BSRR = 0xFFFF0000 | d;
	//GPIOI->BSRRH = 0xFF; //0x1A
	//GPIOI->BSRRL = d; //0x18
	HAL_GPIO_WritePin(GPIOH,LED_CLK_Pin,GPIO_PIN_SET);
}

//以驱动板为单位进行行扫
void LED_Draw_ScanRow(uint8_t row)
{
	HAL_GPIO_WritePin(GPIOI,LED_ST_Pin,GPIO_PIN_RESET);

	current_slice_pos = current_slice + slice_offset;
	if(current_slice_pos > max_slice)
	{
		current_slice_pos -= max_slice;
	}	
	
	if(current_slice_pos < 0){
		current_slice_pos += max_slice;
	}
	
	uint16_t offset = (uint16_t)current_slice_pos * 320 + (uint16_t)row * 40;
	uint8_t* addr = (uint8_t*)(Bank5_SDRAM_ADDR + current_frame * 64000);
	
	for (uint32_t i = offset; i < offset + 40;i++) {
		LED_Transmit_BSRR(~*(addr + i));
	}
	
	HAL_GPIO_WritePin(GPIOI,LED_ST_Pin,GPIO_PIN_SET);
}

//绘制切片
void LED_Draw_Slice()
{
	for (uint8_t row = 0; row < 8; row++) {
		uint32_t start = Get_UsTick();
		LED_Draw_ScanRow(row);
		ScanRow_DelayUs(start,row_scan_delay);
	}
}

//
void LED_Increase_Slice()
{
	if(current_slice < max_slice){
		current_slice++;		
	}
}

void LED_Hall_RESET()
{
	hall_now = Get_UsTick();
	
	if(hall_now - hall_pre > 20000)
	{
		hall_count++;
		hall_ticks += hall_now - hall_pre;
		
		if(hall_count >= max_hall_count){			
			slice_delay = hall_ticks / hall_total_slices;
			row_scan_delay = slice_delay / 8;
			
			__HAL_TIM_SET_AUTORELOAD(&htim2,slice_delay);
			__HAL_TIM_SET_COUNTER(&htim2,0);
				
			hall_count = 0;
			hall_ticks = 0;
		}
		
		hall_pre = hall_now;		
		
		current_slice = 0;
		if(max_frames > 1)
		{
			current_frame++;
			if(current_frame >= max_frames){
				current_frame = 0;
			}
		}
	}
}

void LED_Reset(uint8_t *p)
{
	LED_Init(p[1]);
	//memset(frameData,1,sizeof(frameData));
}

void LED_Set_Slice(uint8_t slice,uint8_t *p)
{
	//memcpy(frameData + slice * 320 ,p,320);	
}

void LED_Set_Frame(uint8_t frame,uint8_t sec,uint8_t *p)
{
	//memcpy(frameData ,p,64000);	
}

void ScanRow_DelayUs(uint32_t tickstart,uint32_t Delay)
{
  while((Get_UsTick() - tickstart) < Delay)
  {
  }
}

void LED_Create_File(uint16_t frames,uint8_t slices)
{
	FIL fdst; 
	UINT bw;
	FRESULT fr;
	
	char b[10] = {"\0"};
	sprintf(b,"0:%d.rjh",0);
	
	uint8_t data[] = {frames >> 8, frames, slices, 0};
	
	fr = f_open(&fdst, b, FA_CREATE_ALWAYS | FA_WRITE);
	fr = f_write(&fdst,data ,4, &bw);
	fr = f_close(&fdst);
}

void LED_Save_Frame(uint8_t frame)
{	
	max_frames = frame + 1;
	
	FIL fdst; 
	UINT bw;
	
	char b[10] = {"\0"};
	sprintf(b,"0:%d.rjh",0);
	
	FRESULT fr = f_open(&fdst, b, FA_OPEN_EXISTING | FA_WRITE);
	if(fr != FR_OK)
		return;
	
	fr = f_lseek(&fdst,f_size(&fdst));
	//fr = f_write(&fdst,frameData ,64000, &bw);
	fr = f_close(&fdst);
}

void LED_SetSliceOffset(int8_t offset)
{
	slice_offset = (slice_offset + offset) % 200;
}

void LED_Slice_Reset()
{
	slice_offset = 0;
}

void LED_Play_File(LED_PLAY_ACTION play)
{
	if(file_changing == 1)
		return;
	
	file_changing = 1;
	
	HAL_NVIC_DisableIRQ(EXTI2_IRQn);
	HAL_TIM_Base_Stop_IT(&htim2);
	
	uint32_t count = Get_File_Count("0:/");
	
	if(play == LED_PLAY_PRE){
		if(file_index == 0)
		{
			file_index = count - 1;
		}
		else{
			file_index--;
		}
	}else{
		if(file_index == count - 1)
		{
			file_index = 0;
		}
		else{
			file_index++;
		}
	}
	
	slice_offset = 0;
	char* b = LED_GetFileName(file_index);
	LED_LoadFile(b);
	
	HAL_NVIC_EnableIRQ(EXTI2_IRQn);
	HAL_TIM_Base_Start_IT(&htim2);
	
	file_changing = 0;
}	

