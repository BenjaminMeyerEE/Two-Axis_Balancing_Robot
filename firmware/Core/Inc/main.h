/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
#define MOTOR_PWM_Pin GPIO_PIN_0
#define MOTOR_PWM_GPIO_Port GPIOC
#define IMU_INT2_Pin GPIO_PIN_2
#define IMU_INT2_GPIO_Port GPIOC
#define IMU_INT2_EXTI_IRQn EXTI2_IRQn
#define BAT_LOW_Pin GPIO_PIN_3
#define BAT_LOW_GPIO_Port GPIOC
#define BAT_LEV_Pin GPIO_PIN_0
#define BAT_LEV_GPIO_Port GPIOA
#define IMU_INT1_Pin GPIO_PIN_1
#define IMU_INT1_GPIO_Port GPIOA
#define IMU_INT1_EXTI_IRQn EXTI1_IRQn
#define DB_TX_Pin GPIO_PIN_2
#define DB_TX_GPIO_Port GPIOA
#define DB_RX_Pin GPIO_PIN_3
#define DB_RX_GPIO_Port GPIOA
#define IMU_SCLK_Pin GPIO_PIN_5
#define IMU_SCLK_GPIO_Port GPIOA
#define IMU_SDO_Pin GPIO_PIN_6
#define IMU_SDO_GPIO_Port GPIOA
#define IMU_SDI_Pin GPIO_PIN_7
#define IMU_SDI_GPIO_Port GPIOA
#define IMU_CS_Pin GPIO_PIN_12
#define IMU_CS_GPIO_Port GPIOB
#define MOTOR_DIR_Pin GPIO_PIN_13
#define MOTOR_DIR_GPIO_Port GPIOB
#define MOTOR_ISENSE_Pin GPIO_PIN_14
#define MOTOR_ISENSE_GPIO_Port GPIOB
#define MOTOR_NSLEEP_Pin GPIO_PIN_15
#define MOTOR_NSLEEP_GPIO_Port GPIOB
#define LED_HB_Pin GPIO_PIN_6
#define LED_HB_GPIO_Port GPIOC
#define LED_FAULT_Pin GPIO_PIN_8
#define LED_FAULT_GPIO_Port GPIOA
#define CAN_RX_Pin GPIO_PIN_11
#define CAN_RX_GPIO_Port GPIOA
#define CAN_TX_Pin GPIO_PIN_12
#define CAN_TX_GPIO_Port GPIOA
#define LIMIT_SW_Pin GPIO_PIN_5
#define LIMIT_SW_GPIO_Port GPIOB
#define ENC_A_Pin GPIO_PIN_6
#define ENC_A_GPIO_Port GPIOB
#define ENC_B_Pin GPIO_PIN_7
#define ENC_B_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
