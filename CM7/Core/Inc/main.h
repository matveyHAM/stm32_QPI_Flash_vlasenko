/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
typedef enum
{
	MT25TL01G_SPI_MODE = 0,     //команды в формате 1-1-1*/
	MT25TL01G_SPI_2IO_MODE,     //команды в формате 1-1-2
	MT25TL01G_SPI_4IO_MODE,     //команды в формате 1-1-4
	MT25TL01G_QPI_MODE          //команды в формате 4-4-4
}MT25TL01G_Mode_t; //тип данных для выбора режимов работы интерфейса

typedef enum
{
	NO_ERROR = 0,
	ERROR_CMD,
	ERROR_TRANSMIT,
	ERROR_RECEIVE,
	ERROR_AUTOPOLLING
}MT25TL01G_Error_t; //тип данных для классификации кодов ошибки

typedef enum
{
	SIZE_64KB = 0,     //команды в формате 1-1-1*/
	SIZE_32KB,     //команды в формате 1-1-2
	SIZE_4KB,     //команды в формате 1-1-4
}MT25TL01G_Erase_t; //Размер области зачистки


#define RESET_ENABLE_CMD 0x66
#define MEMORY_RESET_CMD 0x99
#define READ_STATUS_REG_CMD 0x05
#define ENTER_4_BYTE_ADDRESS_MODE 0xB7
#define	WRITE_ENABLE 0x06
#define	VOL_CONFIG_REG 0x81
#define ENTER_QPI_MODE 0x35
#define SUBSECTOR_32KB_ERASE 0x5C
#define SUBSECTOR_4KB_ERASE 0x21
#define SECTOR_ERASE 0xDC
#define DEFAULT_TIMEOUT 5000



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
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
