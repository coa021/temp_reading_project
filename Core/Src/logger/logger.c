#include "logger/logger.h"

void log_post(const char *msg) {
	xQueueSend(xLogQueue, &msg, 0);
}

//void log_init(QueueHandle_t handle) {
//	handle = xQueueCreate(16, sizeof(const char*));
//	configASSERT(handle != NULL);
//}
