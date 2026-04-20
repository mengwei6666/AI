/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "includes.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_POS2_Pin GPIO_PIN_2
#define LED_POS2_GPIO_Port GPIOE
#define LED_POS1_Pin GPIO_PIN_3
#define LED_POS1_GPIO_Port GPIOE
#define CLEAN_TO_MPZ100_Pin GPIO_PIN_4
#define CLEAN_TO_MPZ100_GPIO_Port GPIOE
#define FAN_ON_OFF_Pin GPIO_PIN_5
#define FAN_ON_OFF_GPIO_Port GPIOE
#define SPI_Y_NSS_Pin GPIO_PIN_0
#define SPI_Y_NSS_GPIO_Port GPIOF
#define SPI_Y_SCK_Pin GPIO_PIN_1
#define SPI_Y_SCK_GPIO_Port GPIOF
#define SPI_Y_MISO_Pin GPIO_PIN_2
#define SPI_Y_MISO_GPIO_Port GPIOF
#define SPI_Y_MOSI_Pin GPIO_PIN_3
#define SPI_Y_MOSI_GPIO_Port GPIOF
#define X_AXIS_ADC_Pin GPIO_PIN_5
#define X_AXIS_ADC_GPIO_Port GPIOF
#define Y_AXIS_ADC_Pin GPIO_PIN_6
#define Y_AXIS_ADC_GPIO_Port GPIOF
#define SPI_Z_NSS_Pin GPIO_PIN_0
#define SPI_Z_NSS_GPIO_Port GPIOC
#define SPI_Z_SCK_Pin GPIO_PIN_1
#define SPI_Z_SCK_GPIO_Port GPIOC
#define SPI_Z_MISO_Pin GPIO_PIN_2
#define SPI_Z_MISO_GPIO_Port GPIOC
#define SPI_Z_MOSI_Pin GPIO_PIN_3
#define SPI_Z_MOSI_GPIO_Port GPIOC
#define WDI_Pin GPIO_PIN_0
#define WDI_GPIO_Port GPIOA
#define KEY_CLEAN_Pin GPIO_PIN_4
#define KEY_CLEAN_GPIO_Port GPIOA
#define KEY_Z_LIMIT_Pin GPIO_PIN_5
#define KEY_Z_LIMIT_GPIO_Port GPIOA
#define KEY_Y_OFF_Pin GPIO_PIN_6
#define KEY_Y_OFF_GPIO_Port GPIOA
#define KEY_MOTION_RELEASE_Pin GPIO_PIN_7
#define KEY_MOTION_RELEASE_GPIO_Port GPIOA
#define KEY_POS1_Pin GPIO_PIN_12
#define KEY_POS1_GPIO_Port GPIOF
#define KEY_POS2_Pin GPIO_PIN_13
#define KEY_POS2_GPIO_Port GPIOF
#define KEY_POS3_Pin GPIO_PIN_14
#define KEY_POS3_GPIO_Port GPIOF
#define KEY_HOME_Pin GPIO_PIN_15
#define KEY_HOME_GPIO_Port GPIOF
#define CWLS_X_Pin GPIO_PIN_7
#define CWLS_X_GPIO_Port GPIOE
#define CWLS_X_EXTI_IRQn EXTI9_5_IRQn
#define CWLS_Y_Pin GPIO_PIN_8
#define CWLS_Y_GPIO_Port GPIOE
#define CWLS_Y_EXTI_IRQn EXTI9_5_IRQn
#define CWLS_Z_Pin GPIO_PIN_9
#define CWLS_Z_GPIO_Port GPIOE
#define CWLS_Z_EXTI_IRQn EXTI9_5_IRQn
#define ORG_X_Pin GPIO_PIN_10
#define ORG_X_GPIO_Port GPIOE
#define ORG_Y_Pin GPIO_PIN_11
#define ORG_Y_GPIO_Port GPIOE
#define ORG_Z_Pin GPIO_PIN_12
#define ORG_Z_GPIO_Port GPIOE
#define CCWLS_X_Pin GPIO_PIN_13
#define CCWLS_X_GPIO_Port GPIOE
#define CCWLS_Y_Pin GPIO_PIN_14
#define CCWLS_Y_GPIO_Port GPIOE
#define CCWLS_Z_Pin GPIO_PIN_15
#define CCWLS_Z_GPIO_Port GPIOE
#define SPI_X_NSS_Pin GPIO_PIN_12
#define SPI_X_NSS_GPIO_Port GPIOB
#define SPI_X_SCK_Pin GPIO_PIN_13
#define SPI_X_SCK_GPIO_Port GPIOB
#define SPI_X_MISO_Pin GPIO_PIN_14
#define SPI_X_MISO_GPIO_Port GPIOB
#define SPI_X_MOSI_Pin GPIO_PIN_15
#define SPI_X_MOSI_GPIO_Port GPIOB
#define SPI_X_OE_Pin GPIO_PIN_9
#define SPI_X_OE_GPIO_Port GPIOD
#define SPI_Y_OE_Pin GPIO_PIN_10
#define SPI_Y_OE_GPIO_Port GPIOD
#define SPI_Z_OE_Pin GPIO_PIN_11
#define SPI_Z_OE_GPIO_Port GPIOD
#define PLS_X_Pin GPIO_PIN_12
#define PLS_X_GPIO_Port GPIOD
#define PLS_Y_Pin GPIO_PIN_13
#define PLS_Y_GPIO_Port GPIOD
#define PLS_Z_Pin GPIO_PIN_14
#define PLS_Z_GPIO_Port GPIOD
#define PLS_RDY_X_Pin GPIO_PIN_2
#define PLS_RDY_X_GPIO_Port GPIOG
#define PLS_RDY_X_EXTI_IRQn EXTI2_IRQn
#define PLS_RDY_Y_Pin GPIO_PIN_3
#define PLS_RDY_Y_GPIO_Port GPIOG
#define PLS_RDY_Y_EXTI_IRQn EXTI3_IRQn
#define PLS_RDY_Z_Pin GPIO_PIN_4
#define PLS_RDY_Z_GPIO_Port GPIOG
#define PLS_RDY_Z_EXTI_IRQn EXTI4_IRQn
#define DIR_X_Pin GPIO_PIN_6
#define DIR_X_GPIO_Port GPIOG
#define DIR_Y_Pin GPIO_PIN_7
#define DIR_Y_GPIO_Port GPIOG
#define DIR_Z_Pin GPIO_PIN_8
#define DIR_Z_GPIO_Port GPIOG
#define ENCODE_A_Pin GPIO_PIN_6
#define ENCODE_A_GPIO_Port GPIOC
#define ENCODE_B_Pin GPIO_PIN_7
#define ENCODE_B_GPIO_Port GPIOC
#define KEY_POS1_POS2_Pin GPIO_PIN_8
#define KEY_POS1_POS2_GPIO_Port GPIOA
#define DEBUG_SWAP_SIGNAL_Pin GPIO_PIN_11
#define DEBUG_SWAP_SIGNAL_GPIO_Port GPIOA
#define DEBUG_SWAP_VBUS_Pin GPIO_PIN_12
#define DEBUG_SWAP_VBUS_GPIO_Port GPIOA
#define RST_X_Pin GPIO_PIN_0
#define RST_X_GPIO_Port GPIOD
#define RST_Y_Pin GPIO_PIN_1
#define RST_Y_GPIO_Port GPIOD
#define RST_Z_Pin GPIO_PIN_2
#define RST_Z_GPIO_Port GPIOD
#define ENA_X_Pin GPIO_PIN_3
#define ENA_X_GPIO_Port GPIOD
#define ENA_Y_Pin GPIO_PIN_4
#define ENA_Y_GPIO_Port GPIOD
#define ENA_Z_Pin GPIO_PIN_5
#define ENA_Z_GPIO_Port GPIOD
#define ALM_X_Pin GPIO_PIN_10
#define ALM_X_GPIO_Port GPIOG
#define ALM_Y_Pin GPIO_PIN_11
#define ALM_Y_GPIO_Port GPIOG
#define ALM_Z_Pin GPIO_PIN_12
#define ALM_Z_GPIO_Port GPIOG
#define I2C_SCL_Pin GPIO_PIN_6
#define I2C_SCL_GPIO_Port GPIOB
#define I2C_SDA_Pin GPIO_PIN_7
#define I2C_SDA_GPIO_Port GPIOB
#define LED_HOME_Pin GPIO_PIN_0
#define LED_HOME_GPIO_Port GPIOE
#define LED_POS3_Pin GPIO_PIN_1
#define LED_POS3_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim7;
extern TIM_HandleTypeDef htim9;
extern ADC_HandleTypeDef hadc3;
extern I2C_HandleTypeDef hi2c2;
extern I2C_HandleTypeDef hi2c1;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
