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
#include "stm32f4xx_hal.h"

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define LD2_Pin GPIO_PIN_5
#define LD2_GPIO_Port GPIOA
#define MOTOR_A_PWM_Pin GPIO_PIN_6
#define MOTOR_A_PWM_GPIO_Port GPIOA
#define MOTOR_B_PWM_Pin GPIO_PIN_7
#define MOTOR_B_PWM_GPIO_Port GPIOA
#define MOTOR_PWM3_RSV_Pin GPIO_PIN_0
#define MOTOR_PWM3_RSV_GPIO_Port GPIOB
#define MOTOR_PWM4_RSV_Pin GPIO_PIN_1
#define MOTOR_PWM4_RSV_GPIO_Port GPIOB
#define MOTOR_BIN1_Pin GPIO_PIN_10
#define MOTOR_BIN1_GPIO_Port GPIOB
#define MOTOR_STBY_Pin GPIO_PIN_7
#define MOTOR_STBY_GPIO_Port GPIOC
#define MOTOR_BIN2_Pin GPIO_PIN_8
#define MOTOR_BIN2_GPIO_Port GPIOA
#define LIDAR_TX_Pin GPIO_PIN_9
#define LIDAR_TX_GPIO_Port GPIOA
#define LIDAR_RX_Pin GPIO_PIN_10
#define LIDAR_RX_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define MOTOR_AIN2_Pin GPIO_PIN_4
#define MOTOR_AIN2_GPIO_Port GPIOB
#define MOTOR_AIN1_Pin GPIO_PIN_5
#define MOTOR_AIN1_GPIO_Port GPIOB
#define SERVO_L_Pin GPIO_PIN_6
#define SERVO_L_GPIO_Port GPIOB
#define SERVO_R_Pin GPIO_PIN_7
#define SERVO_R_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
