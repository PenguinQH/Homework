TASK4-1

```c
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */
/* USER CODE BEGIN 0 */
float Read_Temperature(void)
{
	uint8_t reg = 0x00;          
    uint8_t buf[2];
    int16_t raw;

   
    if (HAL_I2C_Master_Transmit(&hi2c1, 0x48 << 1, &reg, 1, 100) != HAL_OK)
        return -999.0f;

    
    if (HAL_I2C_Master_Receive(&hi2c1, 0x48 << 1, buf, 2, 100) != HAL_OK)
        return -999.0f;

    raw = (int16_t)((buf[0] << 8) | buf[1]);   
    raw >>= 5;                                  

    return raw * 0.125f;                        
}
/* USER CODE END 0 */
/* USER CODE BEGIN 2 */
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

{
    char m[32];
    uint8_t a, found = 0;

    for (a = 0x48; a <= 0x4F; a++)
    {
        if (HAL_I2C_IsDeviceReady(&hi2c1, a << 1, 2, 50) == HAL_OK)
        {
            sprintf(m, "LM75A at 0x%02X\r\n", a);
            HAL_UART_Transmit(&huart1, (uint8_t*)m, strlen(m), 100);
            found = 1;
        }
    }

    if (!found)
        HAL_UART_Transmit(&huart1, (uint8_t*)"NO DEVICE\r\n", 11, 100);
}
/* USER CODE END 2 */
/* USER CODE BEGIN WHILE */
  while (1)
  {
		float T=Read_Temperature();
		char message[32];
		sprintf(message,"Temperature:%.3f C\n",T);
		HAL_UART_Transmit(&huart1,(uint8_t*)message,strlen(message),100);
		HAL_Delay(1000);
/* USER CODE END WHILE */
```

TASK4-2

```c
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
/* USER CODE END Includes */
/* USER CODE BEGIN PV */
#define NSS_LOW() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET)
#define NSS_HIGH() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET)
#define FLASH_ADDR   0x000000
static char read_UART[32];
static char read_SPI[32];
static uint8_t rx_ch;
static uint8_t line_len=0;
/* USER CODE END PV */
/* USER CODE BEGIN 0 */
static void Waitbusy(void)
{
	uint8_t sr,cmd=0x05;
	uint32_t t0=HAL_GetTick();
	do
	{
		NSS_LOW();
		HAL_SPI_Transmit(&hspi1,&cmd,1,100);
		HAL_SPI_Receive(&hspi1,&sr,1,100);
		NSS_HIGH();
		if(HAL_GetTick()-t0>1000)break;
	}while((sr&0x01)==1);
}
static void WriteEnable(void)
{
    uint8_t cmd = 0x06;

    NSS_LOW();
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    NSS_HIGH();
}
static void EraseSector(uint32_t address)
{
	uint8_t buf[4];
	buf[0]=0x20;
	buf[1]=(uint8_t)(address>>16);
	buf[2]=(uint8_t)(address>>8);
	buf[3]=(uint8_t)address;
	WriteEnable();
	NSS_LOW();
	HAL_SPI_Transmit(&hspi1,buf,4,100);
	NSS_HIGH();
	Waitbusy();
	
}
static void Write(uint32_t address,uint8_t*buf,uint32_t len)
{
	uint8_t head[4];
	head[0]=0x02;
	head[1]=(uint8_t)(address>>16);
	head[2]=(uint8_t)(address>>8);
	head[3]=(uint8_t)address;
	WriteEnable();
	NSS_LOW();
	HAL_SPI_Transmit(&hspi1,head,4,100);
	HAL_SPI_Transmit(&hspi1,buf,len,100);
	NSS_HIGH();
	Waitbusy();
}
static void Read(uint32_t address,uint8_t*buf,uint32_t len)
{
	uint8_t head[4];
	head[0]=0x03;
	head[1]=(uint8_t)(address>>16);
	head[2]=(uint8_t)(address>>8);
	head[3]=(uint8_t)address;
	NSS_LOW();
	HAL_SPI_Transmit(&hspi1,head,4,100);
	HAL_SPI_Receive(&hspi1,buf,len,100);
	NSS_HIGH();
}
static void Savedata(uint32_t data)
{
	uint8_t buf[4];
	buf[0]=(uint8_t)data;
	buf[1]=(uint8_t)(data>>8);
	buf[2]=(uint8_t)(data>>16);
	buf[3]=(uint8_t)(data>>24);
	EraseSector(FLASH_ADDR);
	Write(FLASH_ADDR,buf,4);
}
static uint32_t LoadValue(void)
{
    uint8_t buf[4] = {0};

    Read(FLASH_ADDR, buf, 4);

    return (uint32_t)buf[0]
         | ((uint32_t)buf[1] << 8)
         | ((uint32_t)buf[2] << 16)
         | ((uint32_t)buf[3] << 24);
}
/* USER CODE END 0 */
/* USER CODE BEGIN 2 */
	HAL_UART_Receive_IT(&huart1,&rx_ch,1);
	char message[32];
	sprintf(message,"Value=%lu",(unsigned long)LoadValue());
	HAL_UART_Transmit(&huart1,(uint8_t*)message,strlen(message),100);
/* USER CODE END 2 */
/* USER CODE BEGIN WHILE */
  while (1)
  {
/* USER CODE END WHILE */
/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance==USART1)
	{
		char m[64];
		if(rx_ch=='\n')
		{
			read_UART[line_len]='\0';
			line_len=0;
			if(strcmp(read_UART,"READ")==0)
			{
				sprintf(m, "Value = %lu\r\n", (unsigned long)LoadValue());
				HAL_UART_Transmit(&huart1, (uint8_t*)m, strlen(m), 100);
			}
			else
			{
				uint32_t v = (uint32_t)strtoul(read_UART, NULL, 10);

				Savedata(v);

				sprintf(m, "SAVED %lu, READBACK = %lu\r\n",
        (unsigned long)v, (unsigned long)LoadValue());
HAL_UART_Transmit(&huart1, (uint8_t*)m, strlen(m), 100);
			}
		}
		else
		{
			
			if (line_len < sizeof(read_UART) - 1)
				read_UART[line_len++] = (char)rx_ch;
		}			
		HAL_UART_Receive_IT(&huart1,&rx_ch,1);
	}
		
}
/* USER CODE END 4 */
```

TASK4-3——a

```c
/* USER CODE BEGIN PD */
#define CAN_CMD_ID        0x072U
/* USER CODE END PD */
/* USER CODE BEGIN PV */
static uint8_t tx_mode = 0U;
/* USER CODE END PV */
/* USER CODE BEGIN PFP */
static void Send_Mode(uint8_t mode);
/* USER CODE END PFP */
/* USER CODE BEGIN 2 */
if (HAL_CAN_Start(&hcan) != HAL_OK)
{
  Error_Handler();
}
/* USER CODE END 2 */
/* USER CODE BEGIN WHILE */
  while (1)
  {	
		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET)
		{
			HAL_Delay(20);
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET)
			{
				tx_mode^=1;
				Send_Mode(tx_mode);
			}
			while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
{
  HAL_Delay(10U);
}
		}
/* USER CODE END WHILE */
/* USER CODE BEGIN 4 */
static void Send_Mode(uint8_t mode)
{
	CAN_TxHeaderTypeDef tx_header={0};
	uint8_t tx_data[1];
	uint32_t mailbox;
	tx_data[0]=mode;
	tx_header.StdId = CAN_CMD_ID;
  tx_header.IDE = CAN_ID_STD;
  tx_header.RTR = CAN_RTR_DATA;
  tx_header.DLC = 1U;
  tx_header.TransmitGlobalTime = DISABLE;
	HAL_CAN_AddTxMessage(&hcan,&tx_header,tx_data,&mailbox);
	
}
/* USER CODE END 4 */
```

TASK4-3——b

```c
/* USER CODE BEGIN PD */
#define CAN_CMD_ID 0x072U

#define LED_GPIO_Port GPIOC
#define LED_Pin       GPIO_PIN_13
#define LED_ON()      HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET)
#define LED_OFF()     HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET)
/* USER CODE END PD */
/* USER CODE BEGIN PV */
volatile uint8_t led_mode = 0U; //0->light 1->buling
/* USER CODE END PV */
/* USER CODE BEGIN PFP */
static void CAN_Filter_Init(void);
/* USER CODE END PFP */
/* USER CODE BEGIN 2 */
	CAN_Filter_Init();

	if (HAL_CAN_Start(&hcan) != HAL_OK)
	{
		Error_Handler();
	}

	if (HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
	{
		Error_Handler();
	}
/* USER CODE END 2 */
/* USER CODE BEGIN WHILE */
  while (1)
  {
		if(led_mode==0)
		{
			LED_ON();
		}
		if(led_mode==1)
		{
			LED_ON();
			HAL_Delay(250);
			LED_OFF();
			HAL_Delay(250);
		}
/* USER CODE END WHILE */
/* USER CODE BEGIN 4 */
static void CAN_Filter_Init(void)
{
  CAN_FilterTypeDef filter = {0};

  filter.FilterBank = 0U;
  filter.FilterMode = CAN_FILTERMODE_IDMASK;
  filter.FilterScale = CAN_FILTERSCALE_32BIT;
  filter.FilterIdHigh = 0U;
  filter.FilterIdLow = 0U;
  filter.FilterMaskIdHigh = 0U;
  filter.FilterMaskIdLow = 0U;  
  filter.FilterFIFOAssignment = CAN_RX_FIFO0;
  filter.FilterActivation = ENABLE;
  filter.SlaveStartFilterBank = 14U;

  if (HAL_CAN_ConfigFilter(&hcan, &filter) != HAL_OK)
  {
    Error_Handler();
  }
}
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  CAN_RxHeaderTypeDef rx_header;
  uint8_t rx_data[8];

  if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data) != HAL_OK)
  {
    return;
  }

  if ((rx_header.StdId == CAN_CMD_ID) &&
      (rx_header.IDE == CAN_ID_STD) &&
      (rx_header.RTR == CAN_RTR_DATA) &&
      (rx_header.DLC >= 1U) &&
      (rx_data[0] <= 1U))
  {
    led_mode = rx_data[0];
  }
}
/* USER CODE END 4 */
```
