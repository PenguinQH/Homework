TASK2-1  
  /* USER CODE BEGIN 2 */  
  HAL_TIM_Base_Start_IT(&htim2);  
    /* USER CODE END 2 */  
    /* USER CODE BEGIN 4 */  
  void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)  
  {  
	  if(htim->Instance==TIM2)  
	  {  
		  static uint8_t state=1;//state==0->low->press,state==1->high  
		  static uint8_t mode=0;//0--dark,1--light,2--bulingbuling  
		  static uint32_t press_time=0;  
		  static uint8_t tick=0;  
		  static uint8_t cnt_sametime=0;//state_same_count  
		  uint8_t now_state=0;  
		  if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET)  
			  now_state = 0;   
		  else  
			  now_state=1;  
		  if(now_state!=state)//at first,it's low,and after the first press,it's high  
		  {  
			  cnt_sametime+=1;
			  if(cnt_sametime>=2)
			  {
				  cnt_sametime=0;
				  uint8_t last_state=state;
				  state=now_state;
				  if(last_state==1&&now_state==0)//press just now
					  press_time=HAL_GetTick();
				  if(last_state==0&&now_state==1)//songkai just now
				  {	
					  uint32_t during=HAL_GetTick ()-press_time;
					  if(during<=1000)
					  {
						  if(mode==1)
						  	  mode=0;
						  else
							  mode=1;
					  }
					  else
					  {
						  if(mode==2)
							  mode=0;
					  	  else
						  {
							  mode=2;
							  tick=0;	
						  }
						
					  } 
				  }
			  }
		  }
		  else
			  cnt_sametime=0;
		  tick+=1;
		  if(mode==0)
			  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_9,GPIO_PIN_RESET);
		  else if(mode==1)
			  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_9,GPIO_PIN_SET);
		  else if(mode==2)
		  {
			  if(tick>=5)
			  {
				  tick=0;
				  HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_9);
			  }			
		  } 
		
			
	  }
  }
  /* USER CODE END 4 */
  TASK2-2
  呼吸灯：
  PSC=71
  arr=999
  舵机：
  PSC=719
  arr=1999
  占空比=ccr/arr,高电平0.5~2.5ms对应0~180°
  角度 = (脉宽 - 0.5) / 2.0 × 180
  /* USER CODE BEGIN 2 */
	  HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
	  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
    
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
	  int16_t direct_l=1;
	  int16_t direct_s=1;
	  int16_t	ccr_led=0;
	  int16_t ccr_s=50;
	  uint32_t last=0;
    while (1)
    {
		  uint32_t now=HAL_GetTick();
		  if(now-last>=20)                                                                                   
		  {
			  last=now;
			  ccr_led+=direct_l*20;
			  ccr_s+=direct_s*5;
			  if(ccr_led>=999)
				  {
					  ccr_led=999;
					  direct_l=-1;
				  }
			  if(ccr_led<=0)
				  {
					  ccr_led=0;
					  direct_l=1;
				  }
			  if(ccr_s>=250)
			  {
				  ccr_s=250;
				  direct_s=-1;
			  }
			  if(ccr_s<=50)
			  {
				  ccr_s=50;
				  direct_s=1;
			  }
			  __HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,ccr_led);
			  __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,ccr_s);
		  }
      /* USER CODE END WHILE */

      /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
  }

