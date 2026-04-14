#include "shell/shell.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

// helpers

static int split_args(char *line, char **argv, int max_args) {
  //
  int argc = 0;
  char *p = line;

  while (*p && argc < max_args) {
    while (*p && isspace((unsigned char)*p))
      p++;

    if (!*p)
      break;

    argv[argc++] = p;

    while (*p && !isspace((unsigned char)*p)) {
      p++;
    }
    if (*p) {
      *p++ = '\0';
    }
  }
  return argc;
}

static void dispatch(struct shell_t *shell) {
  if (shell->line_len == 0)
    return;

  shell->line_buff[shell->line_len] = '\0';

  char *argv[SHELL_MAX_ARGS];
  int argc = split_args(shell->line_buff, argv, SHELL_MAX_ARGS);

  if (argc == 0)
    return;

  // printf("%s\n\r", argv[0]);
  printf("\r\n");
  for (uint8_t i = 0; i < shell->cfg.cmd_count; i++) {
    if (strcmp(argv[0], shell->cfg.cmd_table[i].name) == 0) {
		shell->cfg.cmd_table[i].handler(argc, argv);
		return;
	}
  }

  printf("Unknown command: %s\r\n", argv[0]);
}

// api

void shell_init(struct shell_t *shell, const struct shell_config_t *cfg) {
  *shell = (struct shell_t){
      .cfg = *cfg,
      .rx_char = 0,
      .rx_queue = NULL,
  };

  shell->rx_queue = xQueueCreate(SHELL_RX_QUEUE_LEN, sizeof(char));
  configASSERT(shell->rx_queue != NULL);

  // kickstart onaj
  HAL_UART_Receive_IT(shell->cfg.huart, &shell->rx_char, 1);
}

void shell_task(void *params) {

  struct shell_t *shell = (struct shell_t *)params;
  char ch;

  printf(">\r\n");

  while (1) {
	  if (xQueueReceive(shell->rx_queue, &ch, portMAX_DELAY) != pdTRUE) {
		  continue;
	  }
	  if (ch == '\r' || ch == '\n') {
		  dispatch(shell);
		  shell->line_len = 0;
		  printf(">\r\n");
	  }
  }
}

void shell_uart_rx_callback(struct shell_t *shell, UART_HandleTypeDef *huart) {

	if (huart->Instance != shell->cfg.huart->Instance) {
		return;
	}

	BaseType_t higher_priority_woken = pdFALSE;

	// TODO: testing reordering of what gets send first
	// current issue i have is that when hitting enter the line gets overwritten with result, and doesnt show what the command was

	// receive
	// echo back

	volatile char ch = shell->rx_char;

	if (ch == '\r' || ch == '\n') {
		//		HAL_UART_Transmit_IT(shell->cfg.huart, &shell->rx_char, 1);
		xQueueSendFromISR(shell->rx_queue, &ch, &higher_priority_woken);
	} else if ((ch == DELETE_ASCII) && shell->line_len > 0) {
		// delete, need to remove char
		shell->line_len--;
		// go back, put empty char, go back
		// printf("\b \b");
		const char erase[] = "\b \b";
		/*
	  Directly making the change to the console, if i do it via queue i dont get that realtime removal on the terminal at all
	  Im probably missing something but ill leave it like this
	   */
		// TODO: Rewrite
		HAL_UART_Transmit_IT(shell->cfg.huart, (uint8_t *)erase, sizeof(erase) - 1);
	} else if (isprint((unsigned char)ch) && shell->line_len < (SHELL_MAX_CMD_LEN - 1)) {
		shell->line_buff[shell->line_len++] = ch;
		// is this bad practice?
		// TODO: Rewrite
		HAL_UART_Transmit_IT(shell->cfg.huart, &shell->rx_char, 1);
	}

	/*
	  Technically i can join the Transmit_IT msg and do all of this in one case?
	ill leave it like this
	*/

	// Removed transmit from here because i dont want to transmit characters if they are over the char limit SHELL_MAX_CMD_LEN-1
	//	HAL_UART_Transmit_IT(shell->cfg.huart, &ch, 1);
	HAL_UART_Receive_IT(shell->cfg.huart, &shell->rx_char, 1);

	portYIELD_FROM_ISR(higher_priority_woken);
}
