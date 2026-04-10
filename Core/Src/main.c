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
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "controller/controller.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <ctype.h>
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
I2C_HandleTypeDef hi2c1;
I2C_HandleTypeDef hi2c2;

UART_HandleTypeDef huart2;

osThreadId defaultTaskHandle;
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2C2_Init(void);
static void MX_USART2_UART_Init(void);
void StartDefaultTask(void const * argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#define EVENT_MODE_CHANGED (1 << 0)
#define EVENT_REDRAW_DISPLAY (1 << 1)

#define DEBOUNCE_PRESS_MS 100
#define DEBOUNCE_RELEASE_MS 100

#define SHELL_MAX_LEN 50

static uint8_t read_user_btn(void);
static uint32_t get_tick_ms(void);

//static void on_idle(void *context);
static void on_press_change_threshold(void *context);
//static void on_hold(void *context);
//static void on_release(void *context);

static struct button_t btn_change_threshold;
static struct tmp75_t tmp75_dev;

SemaphoreHandle_t xButtonSemaphore = NULL;
// to signal the tasks to rerun
EventGroupHandle_t xSystemEvents = NULL;
TaskHandle_t xThresholdTaskHandle;
QueueHandle_t xLogQueue = NULL;

// shell
// TODO: Create separate structure for this
// static QueueHandle_t shell_uart2_bytes;
// uint8_t shell_rx_char = 0;
// SemaphoreHandle_t shell_rx_done = 0;
// static uint16_t shell_rx_len = 0;
// static uint8_t shell_rx_buff[SHELL_MAX_LEN] = { 0 };
// static uint16_t shell_rx_itr = 0;
// volatile static int shell_rx_in_progress = 0;
// QueueHandle_t xQueueHandle = NULL;

static struct shell_t shell;

static void cmd_settemp(int argc, char *argv[]);
static void cmd_status(int argc, char *argv[]);
static void cmd_setthr(int argc, char *argv[]);

static const struct shell_cmd_t shell_cmds[] = {
    {"settemp", cmd_settemp}, {"status", cmd_status}, {"setthr", cmd_setthr}};

static const struct shell_config_t shell_cfg = {
    .huart = &huart2,
    .cmd_table = shell_cmds,
    .cmd_count = sizeof(shell_cmds) / (sizeof(shell_cmds[0])),
};

// logger
static struct logger_t logger;

/*

    btn_state btn;
 */

void vInitTask(void *pvParameters);

void vReadThresholdTask(void *pvParameters);
void vReadTemperatureTask(void *pvParameters);
void vAlarmBlinkLedTask(void *pvParameters);
void vDrawDisplayTask(void *pvParameters);
void vButtonTask(void *pvParameters);
void vLogTask(void *pvParameters);
void vTestTMP75(void *pvParameters);

// void vShellTask(void *pvParams);

// alarm configuration
struct alarm_t alarm;
float g_threshold = 25.5f;

#define ALARM_PORT GPIOC
#define ALARM_PIN GPIO_PIN_13

static void alarm_alert(void *dev);
static void alarm_clear(void *dev);
static float alarm_get_temp(void *dev);
/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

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
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* USER CODE BEGIN RTOS_MUTEX */
	/* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
	/* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
	/* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
	/* add queues, ... */

  //	configASSERT(xButtonSemaphore != NULL);
  // TODO: Move to init task
  // shell_rx_done = xSemaphoreCreateBinary();
  // HAL_UART_Receive_IT(&huart2, &shell_rx_char, 1);

  //   shell_uart2_bytes = xQueueCreate(SHELL_MAX_LEN, sizeof(char));
  //	shell_rx_done = xSemaphoreCreateBinary();

  tmp75_init(&tmp75_dev, &hi2c1, TMP75_ADDR);
  shell_init(&shell, &shell_cfg);
  logger_init(&logger);

  alarm_clear(NULL);
  alarm_init(&alarm, g_threshold, alarm_get_temp, alarm_alert, alarm_clear,
             &tmp75_dev);
  logger_init(&logger);

  printf("init fine\r\n");

  xSystemEvents = xEventGroupCreate();
  //		xQueueHandle = xQueueCreate(1, sizeof(uint8_t));
  configASSERT(xSystemEvents != NULL);

  BaseType_t ret;

  ret = xTaskCreate(vButtonTask, "Threshold Change Button", 128, NULL, 2, NULL);
  configASSERT(ret == pdPASS);

  ret = xTaskCreate(vReadTemperatureTask, "Temperature", 128, NULL, 2, NULL);
  configASSERT(ret == pdPASS);

  ret = xTaskCreate(vDrawDisplayTask, "Display", 256, NULL, 4, NULL);
  configASSERT(ret == pdPASS);

  ret = xTaskCreate(vLogTask, "Logger", 192, &logger, 1, NULL);
  configASSERT(ret == pdPASS);

  ret = xTaskCreate(shell_task, "Shell", 256, &shell, 2, NULL);
  configASSERT(ret == pdPASS);

  xEventGroupSetBits(xSystemEvents, EVENT_MODE_CHANGED | EVENT_REDRAW_DISPLAY);

  //	ret = xTaskCreate(vTestTMP75, "TMP75", 128, NULL, 2, NULL);
  //	configASSERT(ret == pdPASS);

  vTaskStartScheduler();

  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
//  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 128);
//  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
//  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1) {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    printf("hello\r\n");
    HAL_Delay(500);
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

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 400000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PA5 */
  GPIO_InitStruct.Pin = GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PA7 */
  GPIO_InitStruct.Pin = GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
//int uart2_write(int ch) {
//	while (!(USART2->SR & 0x0080)) {
//	}
//	USART2->DR = (ch & 0xFF);
//	return ch;
//}
//
//int uart2_read(void) {
//	while (!(USART2->SR & 0x0020)) {
//	} // wait for char to arrive
//	return USART2->DR;
//}
//
//int __io_putchar(int ch) {
//	//	HAL_UART_Transmit(&huart2, (uint8_t*) &ch, 1, HAL_MAX_DELAY);
//	uart2_write(ch);
//	return ch;
//}
//void USART2_IRQHandler(void) {
//	portBASE_TYPE xHigherPriorityTaskWoken = pdFALSE;
//
//	if (USART2->SR & USART_SR_RXNE) {
//		uint8_t temp = (uint8_t) USART2->DR;
//		HAL_UART_Transmit_IT(&huart2, &temp, 1);
////		xQueueSendFromISR(shell_uart2_bytes, &temp, &xHigherPriorityTaskWoken);
//	}
//
//	portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//
//}
int __io_putchar(int ch) {
	/* Support printf over UART */
	(void) HAL_UART_Transmit(&huart2, (uint8_t*) &ch, 1, 0xFFFFU);
	return ch;
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
  printf("STACK OVERFLOW: %s\r\n", pcTaskName);
  configASSERT(0);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  shell_uart_rx_callback(&shell, &huart2);
}

static void cmd_settemp(int argc, char *argv[]) {
  if (argc < 3) {
    printf("usage: settemp <mode> <value>\r\n");
    return;
  }

  int mode = atoi(argv[1]);
  float val = atof(argv[2]);

  printf("set mode=%d val=%.2f\r\n", mode, val);
}

static void cmd_status(int argc, char *argv[]) {
  float temp = tmp75_read_temperature(&tmp75_dev);
  float threshold = alarm_get_thr(&alarm);
  printf("temp=%.2f threshold=%.2f\r\n", temp, threshold);
}

static void cmd_setthr(int argc, char *argv[]) {

	if (argc < 2) {

		printf("usage: setthr <threshold>\r\n");
		return;
	}

	float threshold = atof(argv[1]);
	alarm_set_thr(&alarm, threshold);

	printf("thr changed to %.2f\r\n", threshold);

	/* signal to queue */
	xEventGroupSetBits(xSystemEvents, EVENT_MODE_CHANGED);
}

static void alarm_alert(void *dev) {
  HAL_GPIO_WritePin(ALARM_PORT, ALARM_PIN, GPIO_PIN_RESET); // on
}
static void alarm_clear(void *dev) {
  HAL_GPIO_WritePin(ALARM_PORT, ALARM_PIN, GPIO_PIN_SET); // off
}

static float alarm_get_temp(void *dev) {
  return tmp75_read_temperature((struct tmp75_t *)dev);
}

void vShellTask(void *pvParams) {}

void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
		StackType_t **ppxTimerTaskStackBuffer, uint32_t *pulTimerTaskStackSize) {
	static StaticTask_t xTimerTaskTCB;
	static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];

	*ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
	*ppxTimerTaskStackBuffer = uxTimerTaskStack;
	*pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
//

//	if (GPIO_Pin == GPIO_PIN_7) {
//		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//		xEventGroupSetBitsFromISR(xSystemEvents, EVENT_TEMP_ALERT,
//				&xHigherPriorityTaskWoken);
//		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//	}
//	if (GPIO_Pin == GPIO_PIN_5) {
//
//		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
//
//		xSemaphoreGiveFromISR(xButtonSemaphore, &xHigherPriorityTaskWoken);
//
//		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
//	}
}

void vInitTask(void *pvParameters) {

  //   tmp75_init(&tmp75_dev, &hi2c1, TMP75_ADDR);
  // shell_init(&shell, &shell_cfg);

  // vTaskDelete(NULL);
}

static uint8_t read_user_btn(void) {
	return HAL_GPIO_ReadPin(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == GPIO_PIN_RESET;
}

static uint32_t get_tick_ms(void) {
	return (uint32_t) pdMS_TO_TICKS(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

// static void on_idle(void *context) {
//	(void) context;
//	logger_log(&logger, "idle\r\n");
// }

static void on_press_change_threshold(void *context) {

  // update_threshold(&current_mode);
  // TODO: CHANGE THIS BEHAVIOUR LATER THIS IS NOT USING ANY CYCLING THRESHOLD
  // MODES! ERROR: WARNING:
  alarm_set_thr(&alarm, alarm_get_thr(&alarm) + 1);

  xEventGroupSetBits(xSystemEvents, EVENT_MODE_CHANGED);
  logger_log(&logger, "pressed\r\n");
}

// static void on_hold(void *context) {
//	(void) context;
//	logger_log(&logger, "held\r\n");
// }
//
// static void on_release(void *context) {
//	(void) context;
//	logger_log(&logger, "released\r\n");
// }

void vTestTMP75(void *pvParameters) {
	volatile uint8_t cfg_reg_val;
	volatile uint16_t tlow_val;
	volatile uint16_t thigh_val;
	volatile uint16_t temp_val;

	HAL_StatusTypeDef status;

// HAL_StatusTypeDef tmp75_write_cr_12(struct tmp75_t* dev)
	tmp75_write_cr_12(&tmp75_dev);
	tmp75_write_tlow(&tmp75_dev, 23.0f);
	tmp75_write_thigh(&tmp75_dev, 29.3f);

	while (1) {
		/*uint8_t tmp75_read_cfg_reg(void);
		 uint16_t tmp75_read_tlow(void);
		 uint16_t tmp75_read_thigh(void);*/
		status = tmp75_read_cfg_reg(&tmp75_dev, &cfg_reg_val);

		printf("cfg:%d\r\n", cfg_reg_val);
		vTaskDelay(pdMS_TO_TICKS(500));

		tlow_val = tmp75_read_tlow(&tmp75_dev);

		printf("low: %d\r\n", tlow_val);
		vTaskDelay(pdMS_TO_TICKS(500));

		thigh_val = tmp75_read_thigh(&tmp75_dev);

		printf("high:%d\r\n", thigh_val);

		temp_val = tmp75_read_temperature(&tmp75_dev);

		printf("temp_val: %d\r\n", temp_val);
		vTaskDelay(pdMS_TO_TICKS(500));

		vTaskDelay(pdMS_TO_TICKS(500));
	}
}

void vLogTask(void *pvParameters) {
	const char *msg;

	while (1) {
		if (xQueueReceive(logger.queue, &msg, portMAX_DELAY) == pdTRUE) {
			printf("%s", msg);
		}
	}
}

void vButtonTask(void *pvParameters) {
	struct button_config_t cfg = { .debounce_press_ms = 120,
			.debounce_release_ms = 120, .hold_threshold_ms = 800, };

	button_init(&btn_change_threshold, read_user_btn, get_tick_ms, &cfg, NULL);

	button_register(&btn_change_threshold, BTN_STATE_PRESSED,
			on_press_change_threshold);

	while (1) {
		button_update(&btn_change_threshold);
		vTaskDelay(pdMS_TO_TICKS(50));
	}
}

void vReadTemperatureTask(void *pvParameters) {
  tmp75_init(&tmp75_dev, &hi2c1, TMP75_ADDR);

  vTaskDelay(pdMS_TO_TICKS(20));
  tmp75_write_cr_12(&tmp75_dev);

  while (1) {
    xEventGroupWaitBits(xSystemEvents, EVENT_MODE_CHANGED, pdTRUE, pdFALSE,
                        pdMS_TO_TICKS(1000));

    alarm_check(&alarm);

    xEventGroupSetBits(xSystemEvents, EVENT_REDRAW_DISPLAY);
  }
}

void vDrawDisplayTask(void *pvParameters) {
	setup();

	vTaskDelay(pdMS_TO_TICKS(200));

	EventBits_t xEventGroupValue;

	while (1) {
		xEventGroupValue = xEventGroupWaitBits(xSystemEvents,
		EVENT_REDRAW_DISPLAY, pdTRUE,
		pdFALSE, portMAX_DELAY);

		if ((xEventGroupValue & EVENT_REDRAW_DISPLAY) != 0) {
                  // what the fuck is this shit
                  // why is this so indented
                  // retarded autoformat on save wtf
                  float temp = tmp75_read_temperature(&tmp75_dev);
                  float threshold = alarm_get_thr(&alarm);

                  draw(temp, threshold);
                }
        }
}

void vApplicationTickHook(void) {
	HAL_IncTick(); // keeps uwTick alive — 1ms per RTOS tick
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
 * @brief  Function implementing the defaultTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
	/* Infinite loop */
	for (;;) {
		osDelay(1);
	}
  /* USER CODE END 5 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
//
  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
//
  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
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
  /* User can add his own implementation to report the file name and line
     number, ex: printf("Wrong parameters value: file %s on line %d\r\n", file,
     line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
