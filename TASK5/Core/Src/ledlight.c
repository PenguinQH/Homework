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