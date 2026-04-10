/*
 * alarm.h
 *
 *  Created on: Mar 18, 2026
 *      Author: coa
 */

#ifndef INC_ALARM_ALARM_H_
#define INC_ALARM_ALARM_H_

#include "main.h"
#include "stm32f1xx_hal.h"
#include <stdbool.h>
/*
#define ALARM_PORT GPIOC
#define ALARM_PIN GPIO_PIN_13

typedef enum {
  ALARM_MODE_1 = 0,
  ALARM_MODE_2,
  ALARM_MODE_3,
  ALARM_MODE_4,
  ALARM_MODE_5,

  /* add only above
ALARM_LEN
} AlarmMode_t;

#define ALARM_THRESHOLD_1 23
#define ALARM_THRESHOLD_2 24
#define ALARM_THRESHOLD_3 25
#define ALARM_THRESHOLD_4 26
#define ALARM_THRESHOLD_5 27

// cycle with %5?

void update_threshold(AlarmMode_t *current_threshold);

float Alarm_GetThreshold(AlarmMode_t mode);

void Alarm_Init();

void Alarm_BlinkLed(float threshold, float temperature);
*/
struct alarm_t {
  float threshold; //

  float (*get_temp)(void *dev); // get current temp
  void (*on_alert)(void *dev);  // execute if temp > threshold
  void (*on_clear)(void *dev);  // clear alert state, optional
  void *dev;                    // device
  bool active;                  // flag if the alarm is active
};

// get_temp would be a function that the user passes to get the current
// temperature of the device i guess? alert would be a function that gets
// executed if the current temp > threshold value

/* this function would execute the alert fn pointer, in here we would check if
   the current temp > threshold? */

void alarm_init(struct alarm_t *alarm, float threshold,
                float (*get_temp)(void *dev), void (*on_alert)(void *dev),
                void (*on_clear)(void *dev), void *dev);
void alarm_check(struct alarm_t *alarm);

/* get threshold  */
float alarm_get_thr(const struct alarm_t *alarm);
/* set threshold */
void alarm_set_thr(struct alarm_t *alarm, float new_threshold);

#endif /* INC_ALARM_ALARM_H_ */
