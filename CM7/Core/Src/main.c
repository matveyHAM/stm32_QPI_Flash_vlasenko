/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
MT25TL01G_Error_t qspi_init_arry[30];
uint16_t reading_data;
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t dst[1024];
uint8_t src[1024];

uint32_t tmp_added_by_prof = 912;
//uint8_t dst2[50];
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);
MT25TL01G_Error_t Write_instruction_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t command);
MT25TL01G_Error_t auto_pull_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t command, uint16_t bit_Mask, uint16_t bit_Match);
MT25TL01G_Error_t Read_reg_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t registr, uint16_t *data);
MT25TL01G_Error_t Write_reg_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t registr, uint16_t *data);
MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t QSPI_WriteData(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout);
MT25TL01G_Error_t Sector_Erase(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode ,uint32_t Address, MT25TL01G_Erase_t Size);
MT25TL01G_Error_t Full_Erase(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode);

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

QSPI_HandleTypeDef hqspi;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_QUADSPI_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
  int32_t timeout;
/* USER CODE END Boot_Mode_Sequence_0 */

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
  /* Wait until CPU2 boots and enters in stop mode or timeout*/
  timeout = 0xFFFF;
  while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
  if ( timeout < 0 )
  {
  Error_Handler();
  }
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
/*HW semaphore Clock enable*/
__HAL_RCC_HSEM_CLK_ENABLE();
/*Take HSEM */
HAL_HSEM_FastTake(HSEM_ID_0);
/*Release HSEM in order to notify the CPU2(CM4)*/
HAL_HSEM_Release(HSEM_ID_0,0);
/* wait until CPU2 wakes up from stop mode */
timeout = 0xFFFF;
while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
if ( timeout < 0 )
{
Error_Handler();
}
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_QUADSPI_Init();
  /* USER CODE BEGIN 2 */

  for (uint16_t q = 0; q < 4; q++) {
 	  for(uint16_t i = 0; i < 256; i++) {
 		  src[i+(256*q)] = i;
 	  }
   }

  qspi_init_arry[0] = Reset_Enable_cmd(&hqspi, MT25TL01G_QPI_MODE);
  qspi_init_arry[1] = Write_instruction_cmd(&hqspi, MT25TL01G_QPI_MODE, MEMORY_RESET_CMD);
  qspi_init_arry[2] = auto_pull_cmd(&hqspi, MT25TL01G_QPI_MODE, READ_STATUS_REG_CMD, 0x0101, 0x0000);
  qspi_init_arry[3] = Reset_Enable_cmd(&hqspi, MT25TL01G_SPI_MODE);
  qspi_init_arry[4] = Write_instruction_cmd(&hqspi, MT25TL01G_SPI_MODE, MEMORY_RESET_CMD);
  qspi_init_arry[5] = Write_instruction_cmd(&hqspi, MT25TL01G_SPI_MODE, ENTER_4_BYTE_ADDRESS_MODE); //4 байтовый режим работы
  qspi_init_arry[6] = Read_reg_cmd(&hqspi, MT25TL01G_SPI_MODE, 0x85, &reading_data);
  qspi_init_arry[7] = Read_reg_cmd(&hqspi, MT25TL01G_SPI_MODE, 0x05, &reading_data); //смотрим, резрешена-ли запись
  qspi_init_arry[8] = Write_instruction_cmd(&hqspi, MT25TL01G_SPI_MODE, WRITE_ENABLE); //разрешаем запись
  qspi_init_arry[9] = Read_reg_cmd(&hqspi, MT25TL01G_SPI_MODE, 0x05, &reading_data); //смотрим, резрешена-ли запись (00000010 00000010 в дате)
  qspi_init_arry[10] = Write_reg_cmd(&hqspi, MT25TL01G_SPI_MODE, VOL_CONFIG_REG, 0x3B3B);//3 dummy cycles
  qspi_init_arry[11] = auto_pull_cmd(&hqspi, MT25TL01G_SPI_MODE, READ_STATUS_REG_CMD, 0x0101, 0x0000); //ждем окончания записи
  qspi_init_arry[12] = Read_reg_cmd(&hqspi, MT25TL01G_SPI_MODE, 0x85, &reading_data); //смотрим, применились ли настройки
  qspi_init_arry[13] = Write_instruction_cmd(&hqspi, MT25TL01G_SPI_MODE, ENTER_QPI_MODE); //переходим в qpi режим
  qspi_init_arry[14] = Read_reg_cmd(&hqspi, MT25TL01G_QPI_MODE, 0x85, &reading_data); //смотрим, жив ли вообще qpi
  qspi_init_arry[15] = Sector_Erase(&hqspi, MT25TL01G_QPI_MODE ,0x100000, SIZE_4KB);
  //qspi_init_arry[16] = QSPI_WriteData(&hqspi, MT25TL01G_QPI_MODE,  0x100000, src, 1000, DEFAULT_TIMEOUT); //пишем 26 элементов
  //qspi_init_arry[16] = QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE, 0x100000, dst, 26, DEFAULT_TIMEOUT);//читаем 26 элементов
  qspi_init_arry[17] = QSPI_WriteData(&hqspi, MT25TL01G_QPI_MODE,  0x100000, src, 1023, DEFAULT_TIMEOUT); //пишем 26 элементов
  qspi_init_arry[18] = QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE, 0x100000, dst, 1024, DEFAULT_TIMEOUT);//читаем 26 элементов
//  qspi_init_arry[15] = QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE, 0x100000, dst, 26, DEFAULT_TIMEOUT);//читаем 26 элементов
//  qspi_init_arry[16] = QSPI_WritePage(&hqspi, MT25TL01G_QPI_MODE,  0x100000, src, 26, DEFAULT_TIMEOUT); //пишем 26 элементов
//  qspi_init_arry[17] = QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE, 0x100000, dst2, 26, DEFAULT_TIMEOUT); //читаем это-же 26 элементов
//  qspi_init_arry[18] = Sector_Erase(&hqspi, MT25TL01G_QPI_MODE ,0x100000, SIZE_4KB);
//  qspi_init_arry[19] = QSPI_FastRead(&hqspi, MT25TL01G_QPI_MODE, 0x100000, dst2, 26, DEFAULT_TIMEOUT); //читаем это-же 26 элементов

  //-------------------------Данный участок кода нужен для проверки системы git
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------
  //---------------------------------------------------------------------------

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

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);
  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief QUADSPI Initialization Function
  * @param None
  * @retval None
  */
static void MX_QUADSPI_Init(void)
{

  /* USER CODE BEGIN QUADSPI_Init 0 */

  /* USER CODE END QUADSPI_Init 0 */

  /* USER CODE BEGIN QUADSPI_Init 1 */

  /* USER CODE END QUADSPI_Init 1 */
  /* QUADSPI parameter configuration*/
  hqspi.Instance = QUADSPI;
  hqspi.Init.ClockPrescaler = 6;
  hqspi.Init.FifoThreshold = 1;
  hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_NONE;
  hqspi.Init.FlashSize = 26;
  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_1_CYCLE;
  hqspi.Init.ClockMode = QSPI_CLOCK_MODE_0;
  hqspi.Init.DualFlash = QSPI_DUALFLASH_ENABLE;
  if (HAL_QSPI_Init(&hqspi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN QUADSPI_Init 2 */

  /* USER CODE END QUADSPI_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

}

/* USER CODE BEGIN 4 */

MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
QSPI_CommandTypeDef command_send;
/* �?нициализия структуры отправки команд */
command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
command_send.Instruction = RESET_ENABLE_CMD;
command_send.AddressMode = QSPI_ADDRESS_NONE;
command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
command_send.DataMode = QSPI_DATA_NONE;
command_send.DummyCycles = 0;
command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
/* Отправка команды */
if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
{
	return ERROR_CMD; //возврат кода ошибки отправки команды
}

return NO_ERROR;
}


MT25TL01G_Error_t Write_instruction_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t command)
{
QSPI_CommandTypeDef command_send;
/* �?нициализия структуры отправки команд */
command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
command_send.Instruction = command;
command_send.AddressMode = QSPI_ADDRESS_NONE;
command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
command_send.DataMode = QSPI_DATA_NONE;
command_send.DummyCycles = 0;
command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;
/* Отправка команды */
if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
{
	return ERROR_CMD; //возврат кода ошибки отправки команды
}

return NO_ERROR;
}

MT25TL01G_Error_t auto_pull_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t command, uint16_t bit_Mask, uint16_t bit_Match)
{

QSPI_CommandTypeDef command_send = {0};
QSPI_AutoPollingTypeDef pull_settings = {0};

/* �?нициализия структуры отправки команд */
command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
command_send.Instruction = command;
command_send.AddressMode = QSPI_ADDRESS_NONE;
command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
command_send.DummyCycles = 2;
command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

pull_settings.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE; //автостоп
pull_settings.StatusBytesSize = 2; //2 байт
pull_settings.Interval = 0x10; //ну, пусть будет 10
pull_settings.Mask = bit_Mask; //смотрим только на 1 бит
pull_settings.Match = bit_Match; // должен быть ноль
pull_settings.MatchMode = QSPI_MATCH_MODE_AND; //все должны совпасть

/* Отправка команды */

if (HAL_QSPI_AutoPolling(qspi, &command_send, &pull_settings, DEFAULT_TIMEOUT) != HAL_OK) {
	return ERROR_AUTOPOLLING;
}

return NO_ERROR;
}

MT25TL01G_Error_t Read_reg_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t registr, uint16_t *data) {

	QSPI_CommandTypeDef command_send = {0};
	uint16_t status_byte;

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = registr;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
	command_send.DummyCycles = 0;
	command_send.NbData = 2;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}

	if (HAL_QSPI_Receive(qspi, &status_byte, DEFAULT_TIMEOUT) != HAL_OK) {
		return ERROR_RECEIVE;
	}

	if(data != NULL) {
		*data = status_byte;
	}

	return NO_ERROR;
}

MT25TL01G_Error_t Write_reg_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t registr, uint16_t *data) {

	QSPI_CommandTypeDef command_send = {0};
	uint16_t status_byte;

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = registr;
	command_send.AddressMode = QSPI_ADDRESS_NONE;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_1_LINE;
	command_send.DummyCycles = 0;
	command_send.NbData = 2;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK) {
			return ERROR_CMD; //возврат кода ошибки отправки команды
		}

	if (HAL_QSPI_Transmit(qspi, &data, DEFAULT_TIMEOUT) != HAL_OK) {
			return ERROR_TRANSMIT;
	}

	return NO_ERROR;
}

MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout) {

	QSPI_CommandTypeDef command_send = {0};

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = 0xED;
	command_send.Address = Address;
	command_send.AddressMode = QSPI_ADDRESS_4_LINES;
	command_send.AddressSize = QSPI_ADDRESS_32_BITS;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
	command_send.DummyCycles = 3;//как и прописали в vol reg
	command_send.NbData = data_size;
	command_send.DdrMode = QSPI_DDR_MODE_ENABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_HALF_CLK_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(hqspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}

	if (HAL_QSPI_Receive(hqspi, data_p, DEFAULT_TIMEOUT) != HAL_OK) {
		return ERROR_RECEIVE;
	}

	return NO_ERROR;

}

MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout) {

	if (Write_instruction_cmd(hqspi, MT25TL01G_QPI_MODE, WRITE_ENABLE) != NO_ERROR) return ERROR_CMD;//разрешаем запись
	if (auto_pull_cmd(hqspi, MT25TL01G_QPI_MODE, READ_STATUS_REG_CMD, 0x0202, 0x0202) != NO_ERROR) return ERROR_AUTOPOLLING; //ждем

	QSPI_CommandTypeDef command_send = {0};

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = 0x12;
	command_send.Address = Address;
	command_send.AddressMode = QSPI_ADDRESS_4_LINES;
	command_send.AddressSize = QSPI_ADDRESS_32_BITS;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
	command_send.DummyCycles = 0;//как и прописали в vol reg
	command_send.NbData = data_size;
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(hqspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}

	if (HAL_QSPI_Transmit(hqspi, data_p, DEFAULT_TIMEOUT) != HAL_OK) {
		return ERROR_TRANSMIT;
	}

	if (auto_pull_cmd(hqspi, MT25TL01G_QPI_MODE, READ_STATUS_REG_CMD, 0x0101, 0x0000) != NO_ERROR) return ERROR_AUTOPOLLING; //ждем

	return NO_ERROR;

}


MT25TL01G_Error_t QSPI_WriteData(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode, uint32_t Address, uint8_t* data_p, uint32_t data_size, uint32_t Timeout) {
	uint32_t pages;
	uint32_t chunk;
	pages = data_size / 512;
	if ((data_size % 512) != 0) {
		pages++;
	}
	for (uint32_t c = 0; c < pages; c++) {
	        uint32_t offset = c * 512;
	        /* Размер последней страницы может быть меньше 512 */
	        chunk = data_size - offset;
	        if (chunk > 512) {
	            chunk = 512;
	        }
	        if (QSPI_WritePage(hqspi, Mode, Address + offset, data_p  + offset, chunk, Timeout) != NO_ERROR) return ERROR_TRANSMIT;
	    }
	 return NO_ERROR;
}


MT25TL01G_Error_t Sector_Erase(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode ,uint32_t Address, MT25TL01G_Erase_t Size) {

	if (Write_instruction_cmd(hqspi, MT25TL01G_QPI_MODE, WRITE_ENABLE) != NO_ERROR) return ERROR_CMD;//разрешаем запись
	if (auto_pull_cmd(hqspi, MT25TL01G_QPI_MODE, READ_STATUS_REG_CMD, 0x0202, 0x0202) != NO_ERROR) return ERROR_AUTOPOLLING; //ждем

	QSPI_CommandTypeDef command_send = {0};

	command_send.InstructionMode = (Mode == MT25TL01G_QPI_MODE) ? QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
	command_send.Instruction = (Size == SIZE_4KB) ? SUBSECTOR_4KB_ERASE : ((Size == SIZE_32KB) ? SUBSECTOR_32KB_ERASE : SECTOR_ERASE);										0x12;//выбор команды
	command_send.Address = Address;
	command_send.AddressMode = QSPI_ADDRESS_4_LINES;
	command_send.AddressSize = QSPI_ADDRESS_32_BITS;
	command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	command_send.DataMode = QSPI_DATA_NONE;
	command_send.DummyCycles = 0;//как и прописали в vol reg
	command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
	command_send.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

	if (HAL_QSPI_Command(hqspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
	{
		return ERROR_CMD; //возврат кода ошибки отправки команды
	}

	if (auto_pull_cmd(hqspi, MT25TL01G_QPI_MODE, READ_STATUS_REG_CMD, 0x0101, 0x0000) != NO_ERROR) return ERROR_AUTOPOLLING; //ждем

	return NO_ERROR;

}

MT25TL01G_Error_t Full_Erase(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode) {

	for (uint16_t i = 0; i < 1024; i++) {
		if (Sector_Erase(hqspi, Mode ,0x000000, SIZE_64KB) != NO_ERROR) return ERROR_CMD;;
	}
	return NO_ERROR;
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

#ifdef  USE_FULL_ASSERT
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
