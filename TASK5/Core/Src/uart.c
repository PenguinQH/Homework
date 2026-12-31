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