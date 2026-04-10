#ifndef APP_TASKS_H_
#define APP_TASKS_H_

#include "app/app.h"

// Code for header body

void vInitTask(void *params);

void vReadThresholdTask(void *params);
void vReadTemperatureTask(void *params);
void vAlarmBlinkLedTask(void *params);
void vDrawDisplayTask(void *params);
void vButtonTask(void *params);
void vLogTask(void *params);
void vTestTMP75(void *params);

#endif //APP_TASKS_H_