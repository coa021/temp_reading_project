#include <alarm/alarm.h>
#include <stdint.h>

void alarm_init(struct alarm_t *alarm, float threshold,
                float (*get_temp)(void *dev), void (*on_alert)(void *dev),
                void (*on_clear)(void *dev), void *dev) {
  // init alarm
  *alarm = (struct alarm_t){
      .threshold = threshold,
      .get_temp = get_temp,
      .on_alert = on_alert,
      .on_clear = on_clear,
      .dev = dev,
      .active = false,
  };
}

void alarm_check(struct alarm_t *alarm) {
  float temp = alarm->get_temp(alarm->dev);

  if (temp > alarm->threshold && !alarm->active) {
    alarm->active = true;
    alarm->on_alert(alarm->dev);
  } else if (temp <= alarm->threshold && alarm->active) {
    alarm->active = false;
    if (alarm->on_clear)
      alarm->on_clear(alarm->dev);
  }
}

/* get threshold  */
float alarm_get_thr(const struct alarm_t *alarm) {
  /* i assume user wont be passing null pointers lol so bold of me */
  return alarm->threshold;
}

/* set threshold */
void alarm_set_thr(struct alarm_t *alarm, float new_threshold) {
  /* im missing some sanity checks probably */
  alarm->threshold = new_threshold;
}
