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
