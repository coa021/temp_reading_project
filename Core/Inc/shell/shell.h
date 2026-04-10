#ifndef SHELL_H_
#define SHELL_H_

#include "FreeRTOS.h"
#include "queue.h"
#include "stm32f1xx_hal.h"
#include <stdint.h>

#define SHELL_MAX_CMD_LEN 50
#define SHELL_MAX_ARGS 5
#define SHELL_RX_QUEUE_LEN SHELL_MAX_CMD_LEN

// Code for header body
//
/*
Header file for the interactive shell functionalities
Goal is to create an api that will let users create their own commands that can
be executed from the shell Interrupt is used here and character will just be
tunneled from the shell back to the shell


I would need func pointer table to store all the functions
i need structure for the command
*/

// like main function, im passing in the number of args and the arguments
typedef void (*shell_cmd_handler_t)(int argc, char *argv[]);

struct shell_cmd_t {
  // command name, handler, length?
  char *name;
  shell_cmd_handler_t handler;
};

struct shell_config_t {
  UART_HandleTypeDef *huart;
  const struct shell_cmd_t *cmd_table;
  uint8_t cmd_count;
};

struct shell_t {
  struct shell_config_t cfg;

  QueueHandle_t rx_queue;
  uint8_t rx_char;

  char line_buff[SHELL_MAX_CMD_LEN];
  uint16_t line_len;
};

void shell_init(struct shell_t *shell, const struct shell_config_t *cfg);
void shell_task(void *params);
void shell_uart_rx_callback(struct shell_t *shell, UART_HandleTypeDef *huart);

#endif // SHELL_H_