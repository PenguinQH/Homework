/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
#define NSS_LOW() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET)
#define NSS_HIGH() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET)
#define FLASH_ADDR   0x000000
static char read_UART[32];
static char read_SPI[32];
static uint8_t rx_ch;
static uint8_t line_len=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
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

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	HAL_UART_Receive_IT(&huart1,&rx_ch,1);
	char message[32];
	sprintf(message,"Value=%lu",(unsigned long)LoadValue());
	HAL_UART_Transmit(&huart1,(uint8_t*)message,strlen(message),100);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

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

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
