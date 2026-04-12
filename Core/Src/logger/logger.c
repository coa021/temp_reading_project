#include "logger/logger.h"

void logger_init(struct logger_t *logger) {
	logger->queue = xQueueCreate(QUEUE_DEPTH, sizeof(const char *));
	configASSERT(logger->queue != NULL);
}

void logger_log(struct logger_t *logger, const char *msg) {
	xQueueSend(logger->queue, &msg, 0);
}
