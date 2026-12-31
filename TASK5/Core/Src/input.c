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
