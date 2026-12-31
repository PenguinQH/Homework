freetops里没写额外的东西
//准备工程
mode.h
```c
#ifndef MODE_H
#define MODE_H 
#include<stdint.h>
#define MODE_SAFE 0U
#define MODE_MANUAL 1U
#define MODE_HOST 2U
extern volatile uint8_t mode;
extern volatile uint16_t manual_angle;
extern volatile uint16_t host_angle;
#endif
mode.c
#include"mode.h"
volatile uint16_t host_angle = 90U;
volatile uint16_t manual_angle = 90U;
volatile uint8_t mode=MODE_SAFE;
```
//输入判断
```c
#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "mode.h"
#include "adc.h"
void StartInputTask(void *argument)
{
	
	static GPIO_PinState stable= GPIO_PIN_SET;
	static GPIO_PinState last_raw = GPIO_PIN_SET;
	static uint8_t same_count = 0;
	static uint8_t press_count=0;
	HAL_ADCEx_Calibration_Start(&hadc1);
	uint32_t adc_raw;
	for(;;)
	{
		GPIO_PinState raw = HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1);
		if(raw!=last_raw)
		{
			last_raw=raw;
			same_count=0U;
		}
		else if(same_count<2U)
		{
			same_count++;
		}
		if((same_count>=2U)&&(last_raw!=stable))
		{
			stable=last_raw;
			if(stable==GPIO_PIN_RESET)
			{
				press_count=(press_count+1)%3;
				if(press_count==0U)
					mode=MODE_SAFE;
				if(press_count==1U)
					mode=MODE_MANUAL;
				if(press_count==2U)
					mode=MODE_HOST;
			}
		}
		HAL_ADC_Start(&hadc1);
			if(HAL_ADC_PollForConversion(&hadc1,10)==HAL_OK)
			{
				adc_raw=HAL_ADC_GetValue(&hadc1);
				manual_angle=(uint16_t)((adc_raw*180U+2047U)/(4095U));
				
			}			
		
		
		vTaskDelay(10);//cut down swing->same_count>=2
	}
		
}
```
//led功能
```c
#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "mode.h"

void StartLEDTask(void *argument)
{
    for (;;)
    {
				if(mode==MODE_SAFE)
				{
					HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_3);	
					vTaskDelay(500);
				}
				else if(mode==MODE_MANUAL)
				{
					HAL_GPIO_WritePin(GPIOA,GPIO_PIN_3,GPIO_PIN_SET);
					vTaskDelay(20);
				}
				else if(mode==MODE_HOST)
				{
					HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_3);
					vTaskDelay(100);
				}
				else
					vTaskDelay(20);
    }
}
```
//舵机功能
```c
#include "cmsis_os.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "mode.h"
#include "tim.h"
void StartServoTask(void *argument)
{
	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_1);
	static uint16_t ccr;
	static uint16_t target_angle;
	TickType_t xLastWakeTime = xTaskGetTickCount();
	for(;;)
	{
		
		if(mode==MODE_MANUAL)
		{
			target_angle=manual_angle;
		}
		else if(mode==MODE_SAFE)
			target_angle=90U;
		else if(mode==MODE_HOST)
			target_angle=host_angle;
		else
			target_angle=90U;
		ccr=target_angle*200U/180U+50U;
		__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,ccr);
		
		vTaskDelayUntil(&xLastWakeTime, 20);
	}
	
}
```
//串口
```c
#include "CRCs.h"
#include "cmsis_os.h"
#include "mode.h"
#include "tim.h"
#include "usart.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
static uint8_t rx_buf[3];
static uint8_t tx_buf[1];
static volatile uint8_t frame_ready=0U;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef*huart)
{
	if(huart->Instance==USART1)
	{
		frame_ready=1U;
	}
}
void StartUARTTask(void *argument)
{
	HAL_UART_Receive_DMA(&huart1,rx_buf,3U);
	for(;;)
	{
		if(frame_ready!=0U)
		{
			frame_ready=0U;
			if(rx_buf[0]==0XA5U)
			{
				if(CRC08_Verify(rx_buf,3U))
				{
					uint8_t angle=rx_buf[1];
					if(angle>180U)
						angle=180U;
					host_angle=angle;
					tx_buf[0]=angle;
					HAL_UART_Transmit(&huart1,tx_buf,1U,100U);
				}
			}
			HAL_UART_Receive_DMA(&huart1,rx_buf,3U);
		}
		
		vTaskDelay(10);
	}
	
}
```
