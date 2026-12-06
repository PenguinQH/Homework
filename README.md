TASK3-1
  因为我没有认真听培训 只看了PPT导致最后才发现文件里有 CRC8的算法，在此之前我跟着ds搓了一个算法，然后录制的时候发现两个 是不一样的于是又换成了给的
    /* USER CODE BEGIN PV */
    uint8_t rx_buf[3];
    uint8_t tx_buf[1];
    volatile uint8_t led=0;
    /* USER CODE END PV */
    /* USER CODE BEGIN 0 */
  static uint8_t crc8(uint8_t *data,uint16_t len)
  {
	  uint8_t crc=0xFF;
	  uint8_t j; 
	  uint16_t i;
	  for(i=0;i<len;i++)
	  {
		  crc^=data[i];
		  for(j=0;j<8;j++)
		  {
		  	  if(crc&0x80)
				  crc=(crc<<1)^0x31;
			  else 
				  crc=(crc<<1);
			
		  }
	  }
	  return crc;
  }
  /* USER CODE END 0 */
   /* USER CODE BEGIN 2 */
	  HAL_UART_Receive_DMA(&huart1 ,rx_buf,3);
	  HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_1);
    /* USER CODE END 2 */
    /* USER CODE BEGIN 4 */
  void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
  {
	  if(huart->Instance==USART1)
	  {
		  if(rx_buf[0]==0xA5)
		  {
			  if(CRC08_Verify(rx_buf,3))
			  {
				  uint8_t angle=rx_buf[1];
				  if(angle>180)
				  	  angle=180;
				  uint16_t ccr;
				  ccr=50+angle*200/180;
				  __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,ccr);
				  tx_buf[0]=angle;
				  HAL_UART_Transmit_DMA(&huart1,tx_buf,1);	
				  HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_8);
			  }
		  }
	  }
	  HAL_UART_Receive_DMA(&huart1,rx_buf,3);
  }
  /* SER CODE END 4 */

  TASK3-2
   /* USER CODE BEGIN PV */
  uint8_t len1=0,len2=0;
  uint8_t cnt_line=0;
  uint8_t ch;
  char line1[33],line2[33];
  /* USER CODE END PV */
  /* USER CODE BEGIN PFP */
  void MAX()
  {
	  uint8_t i,j,k;
	  uint8_t best_begin=0;
	  uint8_t best_len=0;
	  for(i=0;i<len1;i++)
	  {
		  for(j=0;j<len2;j++)
		  {
			  k=0;
			  while(i+k<len1&&j+k<len2&&line1[i+k]==line2[j+k])
			  {
				  k++;
				  if(k>best_len)
				  {
					  best_begin=i;
					  best_len=k;
				  }
			  }
		  }
		
	  }
	  if(best_len==0)
		  HAL_UART_Transmit(&huart1,(uint8_t*)"NONE5\n",5,100);
	  else
	  {
		  HAL_UART_Transmit(&huart1,(uint8_t*)&line1[best_begin],best_len,100);
		  HAL_UART_Transmit(&huart1, (uint8_t*)"\n", 1, 100); 
	  }
  }
  /* USER CODE END PFP */
  /* USER CODE BEGIN 2 */
	  HAL_UART_Receive_IT(&huart1,&ch,1);
    /* USER CODE END 2 */
    /* USER CODE BEGIN 4 */
  void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
  {
	  if(huart->Instance==USART1)
	  {
		  if(ch=='\n')
		  {
			  cnt_line++;
			  if(cnt_line==2)
			  {
				  MAX();
				  cnt_line=0;
				  len1=len2=0;
			  }
		  }
		  else
		  {
			  if(cnt_line==0&&len1<32)
			  {	
				  line1[len1]=ch;
				  len1++;
			  }
			  if(cnt_line==1&&len2<32)
				  line2[len2++]=ch;//it's as same as line[len]=?,len++
		  }
		  HAL_UART_Receive_IT(&huart1,&ch,1);
	  }
  }
  /* USER CODE END 4 */
  TASK3-1(USB)
  main.c就开了一下TIM3输出PWM
  /* USER CODE BEGIN INCLUDE */
  #include "CRCs.h"
  #include "tim.h"
  /* USER CODE END INCLUDE */
  /* USER CODE BEGIN 6 */
		  uint32_t i;
	 	  for(i=0;i+3<=*Len;i+=3)
		  {
			  if(Buf[i]==0xA5&&CRC08_Verify(&Buf[i],3))
			  {
				  uint8_t angle;
				  angle=Buf[i+1];
				  if(angle>180)
					  angle=180;
				  uint32_t ccr=50+(uint16_t)angle*200/180;
				  __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,ccr);
				  tx_buf[0]=angle;
				  CDC_Transmit_FS(tx_buf,1);
			  }
		  }
  TASK3-2（USB）
  /* Private variables ---------------------------------------------------------*/
  char line1[33],line2[33];
  uint8_t cnt_line=0;
  uint8_t len1=0,len2=0;
  /* USER CODE END PV */
  /* USER CODE BEGIN 6 */
	  uint32_t n;
	  for(n=0;n<*Len;n++)
	  {
		  char ch=(char)Buf[n];
		  if(ch=='\n')
		  {
			  cnt_line++;
			  if(cnt_line==2)
			  {
				  SOLVE();
				  len1=0;
				  len2=0;
				  cnt_line=0;
			  }
			
		  }
		  else
			  {
				  if(cnt_line==0&&len1<32)
					  line1[len1++]=ch;
				  if(cnt_line==1&&len2<32)
					  line2[len2++]=ch;
			  }
		
			
	  }
    USBD_CDC_SetRxBuffer(&hUsbDeviceFS, &Buf[0]);
    USBD_CDC_ReceivePacket(&hUsbDeviceFS);
    return (USBD_OK);
    /* USER CODE END 6 */
    /* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */
  void SOLVE(void)
  {
	  uint8_t i,j,k;
	  uint8_t best_begin=0,best_len=0;
	  for(i=0;i<len1;i++)
	  {
		  for(j=0;j<len2;j++)
		  {
			  k=0;
			  while(i+k<len1&&j+k<len2&&line1[i+k]==line2[j+k])
			  {
				  k++;
			  }
			  if(k>best_len)
			  {
				  best_len=k;
				  best_begin=i;
			  }
		  }
	  }
	  if(best_len==0)
		  CDC_Transmit_FS((uint8_t*)"NONE\n",5);
	  else
	  {
		  CDC_Transmit_FS((uint8_t*)&line1[best_begin],best_len);
		  CDC_Transmit_FS((uint8_t*)"\n",1);
	}

