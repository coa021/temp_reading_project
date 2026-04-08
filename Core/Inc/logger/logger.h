#ifndef INC_LOGGER_LOGGER_H_
#define INC_LOGGER_LOGGER_H_

#include "cmsis_os.h"

extern QueueHandle_t xLogQueue;

void log_post(const char *msg);
//void log_init(void);

#endif
