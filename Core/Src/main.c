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
uint8_t rx_byte;//接收到的字节
char line1[33];//第一行字符串
char line2[33]; //第二行字符串
uint8_t current_line = 0;//当前处理的行号
uint8_t char_idx = 0;//当前处理的字符
volatile uint8_t rx_complete = 0; //两行数据都接收完成标志

uint8_t tx_buf[50]; //发送缓冲区
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void FindLongest(char* s1, char* s2, char* result)//寻找最长相同字符串
{
	// 两个字符串的长度
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    
    static int dp[33][33];//用一个二维数组存储判断是否为一样的字符的结果，用static防止溢出
    
    int max_len = 0;
    int end_pos = 0;
	for (int i = 1; i <= len1; i++) //对两个字符串进行逐个遍历
    {
        for (int j = 1; j <= len2; j++) 
        {
			if (s1[i - 1] == s2[j - 1]) 
            {
                dp[i][j] = dp[i-1][j-1] + 1;//相同则在前一个对角线上的数上加1
				if (dp[i][j] > max_len) //如果当前的长度大于最大长度则更新最大长度和结束位置
                {
                    max_len = dp[i][j];
                    end_pos = i; 
                }
            }
			else //如果不相同则置为0
            {
                dp[i][j] = 0; 
            }
        }
    }

	if (max_len == 0)//无相同的字符串回复none
    {
        strcpy(result, "NONE");
    }
    else
    {
        strncpy(result, &s1[end_pos - max_len], max_len);
        result[max_len] = '\0';
    }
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
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if (rx_complete == 1)//如果两行数据都接收完成则进行处理
    {

        char result[33] = {0};
        FindLongest(line1, line2, result);//寻找最长相同字符串
        int len = sprintf((char*)tx_buf, "%s\n", result);//将结果写入发送缓冲区
        HAL_UART_Transmit(&huart1, tx_buf, len, 100);//发送结果
        // 重置状态以接收下一组数据
        current_line = 0;
        char_idx = 0;
        memset(line1, 0, sizeof(line1));
        memset(line2, 0, sizeof(line2));
        rx_complete = 0;
        HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
      }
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
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        if (rx_byte == '\r')//如果接收到回车则不做处理
        {
        }
        else if (rx_byte == '\n')//如果接收到换行
        {
            if (current_line == 0)//如果当前处理的是第一行
            {
                line1[char_idx] = '\0';//在第一行字符串末尾添加结束符
                current_line = 1;//切换到处理第二行
                char_idx = 0;
            }
            else//如果当前处理的是第二行
            {
                line2[char_idx] = '\0';//在第二行字符串末尾添加结束符
                rx_complete = 1;//标记接收完成
            }
        }
        else//如果接收到的是普通字
        {
            if (char_idx < 32)//如果当前处理的字符索引小于32则继续接收
            {
                if (current_line == 0)//分行处理
                    line1[char_idx++] = (char)rx_byte;
                else
                    line2[char_idx++] = (char)rx_byte;
            }
        }

        if (rx_complete == 0)//如果接收未完成则继续接收
        {
            HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
        }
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
