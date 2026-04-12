#include "app/app.h"
#include "app/app_tasks.h"

static struct app_t app;

struct shell_t *app_get_shell(void) {
	return &app.shell;
}
static void cmd_settemp(int argc, char *argv[]);
static void cmd_status(int argc, char *argv[]);
static void cmd_setthr(int argc, char *argv[]);
static void cmd_setconv(int argc, char *argv[]);
static void cmd_help(int argc, char *argv[]);

static const struct shell_cmd_t shell_cmds[] = {
    // {"settemp", cmd_settemp},
    {"status", cmd_status},
    {"setthr", cmd_setthr},
    {"setconv", cmd_setconv},
    {"help", cmd_help}};

void app_init(struct app_t *app, I2C_HandleTypeDef *hi2c1, I2C_HandleTypeDef *hi2c2, UART_HandleTypeDef *huart) {
	app->hi2c1 = hi2c1;
	app->hi2c2 = hi2c2;
	app->huart = huart;

	app->events = xEventGroupCreate();
	configASSERT(app->events != NULL);

	struct shell_config_t shell_cfg = {
	    .huart = app->huart,
	    .cmd_table = shell_cmds,
	    .cmd_count = sizeof(shell_cmds) / sizeof(shell_cmds[0]),
	};

	shell_init(&app->shell, &shell_cfg);
}

void app_run(struct app_t *app) {
	printf("init fine\r\n");

	BaseType_t ret;

	ret = xTaskCreate(vButtonTask, "ThresholdBtn", 128, app, 2, NULL);
	configASSERT(ret == pdPASS);

	ret = xTaskCreate(vReadTemperatureTask, "Temp", 128, app, 2, NULL);
	configASSERT(ret == pdPASS);

	ret = xTaskCreate(vDrawDisplayTask, "LCD", 256, app, 4, NULL);
	configASSERT(ret == pdPASS);

	ret = xTaskCreate(vLogTask, "Logger", 192, app, 1, NULL);
	configASSERT(ret == pdPASS);

	ret = xTaskCreate(shell_task, "Shell", 256, &app->shell, 2, NULL);
	configASSERT(ret == pdPASS);

	xEventGroupSetBits(app->events, EVENT_MODE_CHANGED | EVENT_REDRAW_DISPLAY);

	//	ret = xTaskCreate(vTestTMP75, "TMP75", 128, NULL, 2, NULL);
	//	configASSERT(ret == pdPASS);

	vTaskStartScheduler();
}

void app_start(I2C_HandleTypeDef *hi2c1,
               I2C_HandleTypeDef *hi2c2,
               UART_HandleTypeDef *huart) {
	app_init(&app, hi2c1, hi2c2, huart);
	app_run(&app);
}

static void cmd_settemp(int argc, char *argv[]) {
	if (argc < 3) {
		printf("usage: settemp <mode> <value>\r\n");
		return;
	}
	int mode = atoi(argv[1]);
	float val = atof(argv[2]);
	printf("set mode=%d val=%.2f\r\n", mode, val);
}

static void cmd_setconv(int argc, char *argv[]) {
	if (argc < 2) {
		printf("usage: setconv <conversion_integer>\r\nconversion_integer: (0 - 0.5 | 1 - 0.25 | 2 - 0.125 | 3 - 0.0625)\r\n");
		return;
	}

	int conversion = atoi(argv[1]);
	tmp75_write_conversion(&app.tmp75, conversion);
}

static void cmd_status(int argc, char *argv[]) {
	(void)argc;
	(void)argv;
	float temp = tmp75_read_temperature(&app.tmp75);
	float threshold = alarm_get_thr(&app.alarm);
	float conversion = tmp75_read_conversion(&app.tmp75);

	printf("temp=%.2f, threshold=%.2f, conversion rate=%.4f\r\n", temp, threshold, conversion);
}

static void cmd_help(int argc, char *argv[]) {
	printf("available commands:\r\n");
	// i shouldve simply got the arr size from dividing the size lol
	for (uint8_t i = 0; i < app.shell.cfg.cmd_count; i++) {
		printf("\t%s\r\n", shell_cmds[i].name);
	}
}

static void cmd_setthr(int argc, char *argv[]) {
	if (argc < 2) {
		printf("usage: setthr <value>\r\n");
		return;
	}
	float threshold = atof(argv[1]);
	alarm_set_thr(&app.alarm, threshold);
	xEventGroupSetBits(app.events, EVENT_MODE_CHANGED);
	printf("thr changed to %.2f\r\n", threshold);
}