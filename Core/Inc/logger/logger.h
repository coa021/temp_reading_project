#ifndef INC_LOGGER_LOGGER_H_
#define INC_LOGGER_LOGGER_H_

#include "cmsis_os.h"

#define QUEUE_DEPTH 16

// extern QueueHandle_t xLogQueue;

// void log_post(const char *msg);
// void log_init(void);

struct logger_t {
	QueueHandle_t queue;
	// decouple the print message with fn pointer, what if user doesnt want to use printf? idk honestly?
};

void logger_init(struct logger_t *logger);
void logger_log(struct logger_t *logger, const char *msg); // this could call that internal function pointer? no idk? i mean this doesnt make sense very much lol im making a function to call function without additional logic

#endif
