#include <stdio.h>

#include "stm32f1xx_hal.h"

#include "display/my_display.h"
#include "app/app_tasks.h"


// btn helpers
static uint8_t read_user_btn(void) {
    return HAL_GPIO_ReadPin(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == GPIO_PIN_RESET;
}

static uint32_t get_tick_ms(void) {
    return (uint32_t)pdMS_TO_TICKS(xTaskGetTickCount() * portTICK_PERIOD_MS);
}

static void on_btn_press(void *context) {
    struct app_t *app = (struct app_t *)context;
    alarm_set_thr(&app->alarm, alarm_get_thr(&app->alarm) + 1.0f);
    xEventGroupSetBits(app->events, EVENT_MODE_CHANGED);
    logger_log(&app->logger, "threshold changed\r\n");
}

// alarm helpers
static float on_get_temp(void *dev) {
    return tmp75_read_temperature((struct tmp75_t *)dev);
}

static void on_alert(void *dev) {
    (void)dev;
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
}

static void on_clear(void *dev) {
    (void)dev;
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
}

// tasks
void vLogTask(void *params) {
    struct app_t *app = (struct app_t *)params;
    const char *msg;

    logger_init(&app->logger);

    while (1) {
        if (xQueueReceive(app->logger.queue, &msg, portMAX_DELAY) == pdTRUE) {
            printf("%s", msg);
        }
    }
}

void vButtonTask(void *params) {
    struct app_t *app = (struct app_t *)params;

    struct button_config_t cfg = {
        .debounce_press_ms   = 120,
        .debounce_release_ms = 120,
        .hold_threshold_ms   = 800,
    };

	button_init(&app->btn, read_user_btn, get_tick_ms, &cfg, app);
	button_register(&app->btn, BTN_STATE_PRESSED, on_btn_press);

	while (1) {
        button_update(&app->btn);
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void vReadTemperatureTask(void *params) {
    struct app_t *app = (struct app_t *)params;

    tmp75_init(&app->tmp75, app->hi2c1, TMP75_ADDR);
    vTaskDelay(pdMS_TO_TICKS(20));
    tmp75_write_cr_12(&app->tmp75);

    alarm_init(&app->alarm, 25.0f, on_get_temp, on_alert, on_clear, &app->tmp75);

	if (app->alarm.on_clear != NULL)
		on_clear(&app->alarm);

	while (1) {
		xEventGroupWaitBits(app->events, EVENT_MODE_CHANGED,
                            pdTRUE, pdFALSE, pdMS_TO_TICKS(1000));
        alarm_check(&app->alarm);
        xEventGroupSetBits(app->events, EVENT_REDRAW_DISPLAY);
	}
}

void vDrawDisplayTask(void *params) {
    struct app_t *app = (struct app_t *)params;

    ssd1306_Init();

    vTaskDelay(pdMS_TO_TICKS(200));

    EventBits_t bits;

    while (1) {
        bits = xEventGroupWaitBits(app->events, EVENT_REDRAW_DISPLAY,
                                   pdTRUE, pdFALSE, portMAX_DELAY);

        if (bits & EVENT_REDRAW_DISPLAY) {
            float temp      = tmp75_read_temperature(&app->tmp75);
            float threshold = alarm_get_thr(&app->alarm);
            draw(temp, threshold);
        }
    }
}
