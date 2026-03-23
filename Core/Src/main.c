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

#include "main.h"
#include "math.h"
#include "adc.h"
#include "dma.h"
#include "OLED.h"

volatile uint16_t adc_buf[2] = {0};
static  uint16_t  adc_ch1_raw=0;
static uint16_t  adc_ch2_raw=0;
void SystemClock_Config(void);
uint32_t NTC_CalcTempByBValue(uint32_t adc_val);

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  HAL_Init();
	OLED_Init();
  SystemClock_Config();
	MX_DMA_Init();     // 初始化DMA（开时钟）
  MX_ADC_Init();     // 初始化ADC（配置参数、通道、绑定DMA）
	HAL_ADCEx_Calibration_Start(&hadc);
  /* USER CODE BEGIN 2 */
	OLED_ShowCHinese(1, 1, 0);
	OLED_ShowCHinese(1, 2, 1);
	OLED_ShowCHinese(1, 3, 4);
	OLED_ShowCHinese(1, 4, 5);
	OLED_ShowCHinese(2, 1, 2);
	OLED_ShowCHinese(2, 2, 3);
	OLED_ShowCHinese(2, 3, 4);
	OLED_ShowCHinese(2, 4, 5);
	OLED_ShowNum8x20(1, 10, 0,3);
	OLED_ShowNum8x20(2, 10, 0,3);
	OLED_ShowCHinese(1, 7, 6);//℃符号
	OLED_ShowCHinese(2, 7, 6);//℃符号
  /* USER CODE END 2 */
	HAL_ADC_Start_DMA(&hadc, (uint32_t*)adc_buf, 2);  

  while (1)
  {
    /* USER CODE END WHILE */
		HAL_Delay(500);
		adc_ch1_raw = adc_buf[0]+(uint32_t)10;
		adc_ch2_raw = adc_buf[1];
		adc_ch1_raw = NTC_CalcTempByBValue(adc_ch1_raw);  // ADC_IN1（PA1）的原始数字量（0~4095）
    adc_ch2_raw = NTC_CalcTempByBValue(adc_ch2_raw);  // ADC_IN2（PA2）的原始数字量（0~4095）
		
		OLED_ShowNum8x20(1, 10, adc_ch1_raw,3);
		OLED_ShowNum8x20(2, 10, adc_ch2_raw,3);
//    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}


uint32_t NTC_CalcTempByBValue(uint32_t adc_val)
{
    float ntc_voltage = 0.0f;
    float ntc_resistance = 0.0f;
    float ln_resistance = 0.0f;
    float temp_kelvin = 0.0f;
    float temp_celsius = 0.0f;

    //计算NTC两端的电压
    ntc_voltage = (float)adc_val * 3.297f / 4095.0f;

    //计算NTC的阻值
    ntc_resistance = 10000.0f * ntc_voltage / (3.3f - ntc_voltage);

    // 3. 使用B值公式计算温度
    ln_resistance = logf(ntc_resistance / 10000.0f);  // 自然对数
    temp_kelvin = 1.0f / (1.0f / 298.15f + ln_resistance / 3950.0f);
    temp_celsius = temp_kelvin - 273.15f;  // 转摄氏度

    // 4. 转换为0.1℃单位返回
    return (uint32_t)temp_celsius ;
}
/* USER CODE END 1 */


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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI14|RCC_OSCILLATORTYPE_HSI48;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.HSI14State = RCC_HSI14_ON;
  RCC_OscInitStruct.HSI14CalibrationValue = 16;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI48;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
